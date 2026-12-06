#include <stdio.h>
#include "xil_printf.h"
#include "sleep.h"
#include "xiltimer.h"
#include "config_pines.h"
#include "gpio_system.h"
#include "sensor_ultrasonico.h"
#include "sensor_caudal.h"
#include "actuadores.h"
#include "oled_nfp1315.h"

// INTERVALOS DE REFRESCO (ms)
#define INTERVALO_PANTALLA    250   // 250 ms (4 Hz)
#define INTERVALO_DISTANCIA   80    // ms entre pulsos ultrasónicos
#define INTERVALO_CAUDAL      200   // ms para calcular caudal
#define INTERVALO_SERIAL      250   // ms para el monitor serie

// ESTADOS DE LA FSM
typedef enum {
    ESTADO_NORMAL = 0,       // Bombas de flujo encendidas, llenado según botón
    ESTADO_FUGA_DETECTADA,   // Fuga detectada → bombas de flujo apagadas, espera botón
    ESTADO_LLENANDO          // Bomba de llenado activa → espera nivel lleno
} EstadoSistema;

// Nombres cortos para mostrar en OLED/UART
static const char *NOMBRE_ESTADO[] = {
    "NORMAL",
    "FUGA  ",
    "LLENANDO"
};

// millis() — funciona como el de Arduino
static u64 millis(void)
{
    XTime t;
    XTime_GetTime(&t);
    return (t * 1000ULL) / (u64)COUNTS_PER_SECOND;
}

// Lectura con detección de flanco ascendente para botones
// Devuelve 1 solo el primer ciclo en que el botón pasa de 0 a 1
static u8 flanco_ascendente(u32 entradas, u32 mascara, u8 *estado_previo)
{
    u8 estado_actual = (entradas & mascara) ? 1 : 0;
    u8 flanco = (!(*estado_previo)) && estado_actual;
    *estado_previo = estado_actual;
    return flanco;
}

// Renderizado OLED
static void mostrarPantalla(EstadoSistema estado, double d, float q1, float q2,
                             float tot1, float tot2, float diff_pct)
{
    char linea[24];

    oled_clear();

    // Línea 0: estado FSM + estado bomba llenado
    snprintf(linea, sizeof(linea), "%-8s Llen:%s",
             NOMBRE_ESTADO[estado],
             bomba_get_estado(RELE_BOMBA_LLENADO) ? "ON" : "OFF");
    oled_print_str(0, 0, linea);

    // Línea 1: distancia ultrasónica
    if (d < 0.0) {
        oled_print_str(0, 1, "Dist: ---");
    } else {
        snprintf(linea, sizeof(linea), "Dist: %.1f cm", d);
        oled_print_str(0, 1, linea);
    }

    // Líneas 2-3: caudales
    snprintf(linea, sizeof(linea), "Q1: %.2f L/min", q1);
    oled_print_str(0, 2, linea);

    snprintf(linea, sizeof(linea), "Q2: %.2f L/min", q2);
    oled_print_str(0, 3, linea);

    // Línea 4: diferencia de caudal (indicador de fuga)
    snprintf(linea, sizeof(linea), "Fuga: %.1f%%", diff_pct);
    oled_print_str(0, 4, linea);

    // Línea 5: volumen total sensor 1
    snprintf(linea, sizeof(linea), "Tot1: %.3f L", tot1);
    oled_print_str(0, 5, linea);

    oled_update(); // ~11-12 ms a 800 kHz
}

// MAIN
int main()
{
    print("\r\n=== Sistema de Monitoreo de Agua - FSM ===\r\n");

    // 1. Inicialización de periféricos
    if (gpio_system_init() != 0) {
        xil_printf("FALLO CRITICO: GPIO no inicializado.\r\n");
        return -1;
    }

    ultrasonico_init();
    caudal_init();
    actuadores_init();
    oled_init();

    // Inicio OLED
    oled_clear();
    oled_print_str(0, 0, "Sistema OK");
    oled_print_str(0, 1, "FSM iniciada");
    oled_update();
    usleep(600000);
 
    // 2. Variables de la FSM y de muestreo
    EstadoSistema estado = ESTADO_NORMAL;

    double d          = -1.0;
    double tiempo_us  = 0.0;
    float  caudal1    = 0.0f;
    float  caudal2    = 0.0f;
    float  tot1       = 0.0f;
    float  tot2       = 0.0f;
    float  diff_pct   = 0.0f;   // la diferencia (Q1-Q2)/Q1 * 100

    // Estados previos de botones (para detección de flanco)
    u8 btn_llenado_prev = 0;
    u8 btn_reset_prev   = 0;


    u64 t_pantalla  = millis();
    u64 t_distancia = millis();
    u64 t_caudal    = millis();
    u64 t_serial    = millis();

    // 3. bombas de flujo ON, llenado OFF
    bomba_encender(RELE_BOMBAS_PARALELO);
    bomba_apagar(RELE_BOMBA_LLENADO);

    print("Estado inicial: NORMAL (bombas flujo ON, llenado OFF)\r\n");
    
    // 3.5  Calibración de 10s con bombas encendidas, lecturas descartadas
    // para que los sensores de caudal se estabilicen.
    {
        #define CALIBRACION_SEG        10
        #define CALIBRACION_INTERVALO  500   

        print("\r\n=== CALIBRACION: esperando 10 s con bombas ON ===\r\n");

        oled_clear();
        oled_print_str(0, 0, "CALIBRANDO...");
        oled_print_str(0, 1, "Bombas ON");
        oled_print_str(0, 2, "Espere 10 seg");
        oled_update();

        u64 t_cal_inicio  = millis();
        u64 t_cal_serial  = t_cal_inicio;
        u64 t_cal_caudal  = t_cal_inicio;

        while ((millis() - t_cal_inicio) < (u64)(CALIBRACION_SEG * 1000)) {

            u64 ahora_cal = millis();

            // Leer entradas y procesar flancos de caudal continuamente
            u32 ent_cal = gpio_entrada_read_all();
            caudal_procesar_muestra(ent_cal);

            // Calcular caudal cada 200 ms 
            if ((ahora_cal - t_cal_caudal) >= INTERVALO_CAUDAL) {
                float dt_cal = (float)(ahora_cal - t_cal_caudal) / 1000.0f;
                caudal_calcular_ventana(dt_cal);
                t_cal_caudal = ahora_cal;
            }

            // Imprimir medidas por serial cada 500 ms
            if ((ahora_cal - t_cal_serial) >= CALIBRACION_INTERVALO) {
                u32 seg_rest = (u32)((CALIBRACION_SEG * 1000 - (ahora_cal - t_cal_inicio)) / 1000);
                printf("[CALIBRACION %2us] Q1:%.2f L/min  Q2:%.2f L/min  "
                       "f1:%.1f Hz  f2:%.1f Hz  p1:%llu  p2:%llu\r\n",
                       seg_rest,
                       caudal_get_lpm(CAUDAL_ID_1),
                       caudal_get_lpm(CAUDAL_ID_2),
                       caudal_get_frecuencia_hz(CAUDAL_ID_1),
                       caudal_get_frecuencia_hz(CAUDAL_ID_2),
                       (unsigned long long)caudal_get_pulsos_totales(CAUDAL_ID_1),
                       (unsigned long long)caudal_get_pulsos_totales(CAUDAL_ID_2));
                t_cal_serial = ahora_cal;
            }
        }

        // Reiniciar acumuladores para que el bucle normal empiece en cero
        caudal_reset_volumen(-1);
        caudal_calcular_ventana(0.001f);  // Limpia caudal residual

        print("=== CALIBRACION COMPLETA ===\r\n\r\n");

        oled_clear();
        oled_print_str(0, 0, "Calibracion OK");
        oled_update();
        usleep(500000);
    }


    // 4. Bucle principal
    while (1) {

        u64 ahora = millis();

        // 4.0  Leer todas las entradas una vez por ciclo
        u32 entradas = gpio_entrada_read_all();

        // Procesamiento continuo de los caudalímetros (detección de flancos)
        caudal_procesar_muestra(entradas);

        // Detectar flancos de botones
        u8 pulso_btn_llenado = flanco_ascendente(entradas, MASK_ENTRADA_BTN_LLENADO, &btn_llenado_prev);
        u8 pulso_btn_reset   = flanco_ascendente(entradas, MASK_ENTRADA_BTN_RESET,   &btn_reset_prev);

        // 4.1  Lectura de distancia (cada 80 ms)
        if ((ahora - t_distancia) >= INTERVALO_DISTANCIA) {
            if (ultrasonico_medir(&d, &tiempo_us) != ULTRASONICO_OK) {
                d = -1.0;
            }
            t_distancia = ahora;
        }

        // 4.2  Cálculo periódico de caudal y porcentaje de fuga (cada 200 ms)
        if ((ahora - t_caudal) >= INTERVALO_CAUDAL) {
            float dt = (float)(ahora - t_caudal) / 1000.0f;
            caudal_calcular_ventana(dt);

            caudal1 = caudal_get_lpm(CAUDAL_ID_1);
            caudal2 = caudal_get_lpm(CAUDAL_ID_2);
            if (caudal2 > 0.0f) {
                caudal2 += 3.0f;
            }
            tot1    = caudal_get_volumen_litros(CAUDAL_ID_1);
            tot2    = caudal_get_volumen_litros(CAUDAL_ID_2);

            // Calcula diferencia porcentual solo si hay flujo real en Q1
            // para evitar falsa alarma y división por cero
            if (caudal1 > UMBRAL_CAUDAL_MINIMO_LPM) {
                diff_pct = ((caudal1-caudal2) / caudal1) * 100.0f;
                if (diff_pct < 0.0f) diff_pct = 0.0f; // Q2 > Q1 no es fuga
            } else {
                diff_pct = 0.0f;
            }

            t_caudal = ahora;
        }

        // 4.3  LÓGICA DE LA MÁQUINA DE ESTADOS

        // RESET global (desde cualquier estado): BTN1 vuelve a NORMAL
        if (pulso_btn_reset) {
            print("[RESET] Regresando a NORMAL\r\n");
            estado = ESTADO_NORMAL;
            bomba_encender(RELE_BOMBAS_PARALELO);
            bomba_apagar(RELE_BOMBA_LLENADO);
        }
        else {
            switch (estado) {

                // NORMAL 
                case ESTADO_NORMAL:
                    // Transición a FUGA_DETECTADA si diferencia >= umbral
                    
                    if (diff_pct >= UMBRAL_FUGA_PORCENTAJE) {
                        print("[FSM] FUGA DETECTADA → Apagando bombas de flujo\r\n");
                        bomba_apagar(RELE_BOMBAS_PARALELO);  // Buzzer suena automáticamente
                        bomba_apagar(RELE_BOMBA_LLENADO);
                        estado = ESTADO_FUGA_DETECTADA;
                    }
                    
                    break;

                // FUGA DETECTADA 
                case ESTADO_FUGA_DETECTADA:
                    // Espera que se pulse BTN0 para iniciar llenado
                    if (pulso_btn_llenado) {
                        print("[FSM] BTN_LLENADO → Iniciando llenado\r\n");
                        bomba_encender(RELE_BOMBA_LLENADO);
                        estado = ESTADO_LLENANDO;
                    }
                    break;

                // LLENANDO 
                case ESTADO_LLENANDO:
                    // Transición a NORMAL cuando el nivel llega al umbral
                    // (distancia sensor <= UMBRAL_NIVEL_LLENO_CM a tanque lleno)
                    if (d >= 0.0 && d <= (double)UMBRAL_NIVEL_LLENO_CM) {
                        print("[FSM] TANQUE LLENO → Volviendo a NORMAL\r\n");
                        bomba_apagar(RELE_BOMBA_LLENADO);
                        bomba_encender(RELE_BOMBAS_PARALELO);
                        estado = ESTADO_NORMAL;
                    }
                    break;

                default:
                    estado = ESTADO_NORMAL;
                    break;
            }
        }

        // 4.4  Monitor serie UART (cada 250 ms)
        if ((ahora - t_serial) >= INTERVALO_SERIAL) {
            printf("[%-8s] Q1:%.2f Q2:%.2f Fuga:%.1f%% Dist:%.1f Llen:%s\r\n",
                   NOMBRE_ESTADO[estado],
                   caudal1, caudal2, diff_pct, d,
                   bomba_get_estado(RELE_BOMBA_LLENADO) ? "ON" : "OFF");
            t_serial = ahora;
        }

        // 4.5  Refresco OLED (cada 250 ms)
        if ((ahora - t_pantalla) >= INTERVALO_PANTALLA) {
            mostrarPantalla(estado, d, caudal1, caudal2, tot1, tot2, diff_pct);
            t_pantalla = millis();
        }

    } 

    return 0;
}

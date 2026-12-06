#include "sensor_caudal.h"
#include "gpio_system.h"
#include "config_pines.h"
#include "xiltimer.h"

typedef struct {
    u32 pulsos_en_ventana;
    u64 pulsos_totales;
    u8  estado_anterior;
    float frecuencia_hz;
    float caudal_lpm;
    float caudal_mls;
    float volumen_litros;
} SensorCaudalInfo;

static SensorCaudalInfo sensores[NUM_CAUDALIMETROS];

void caudal_init(void)
{
    u32 entradas_init = gpio_entrada_read_all();

    for (int i = 0; i < NUM_CAUDALIMETROS; i++) {
        sensores[i].pulsos_en_ventana = 0;
        sensores[i].pulsos_totales = 0;
        sensores[i].frecuencia_hz = 0.0f;
        sensores[i].caudal_lpm = 0.0f;
        sensores[i].caudal_mls = 0.0f;
        sensores[i].volumen_litros = 0.0f;
    }

    sensores[CAUDAL_ID_1].estado_anterior = (entradas_init & MASK_ENTRADA_CAUDAL1) ? 1 : 0;
    sensores[CAUDAL_ID_2].estado_anterior = (entradas_init & MASK_ENTRADA_CAUDAL2) ? 1 : 0;
}

void caudal_procesar_muestra(u32 reg_entradas)
{
    u8 estado1 = (reg_entradas & MASK_ENTRADA_CAUDAL1) ? 1 : 0;
    u8 estado2 = (reg_entradas & MASK_ENTRADA_CAUDAL2) ? 1 : 0;

    // Detección de flanco de subida sensor 1 (0 -> 1)
    if (estado1 == 1 && sensores[CAUDAL_ID_1].estado_anterior == 0) {
        sensores[CAUDAL_ID_1].pulsos_en_ventana++;
        sensores[CAUDAL_ID_1].pulsos_totales++;
    }
    sensores[CAUDAL_ID_1].estado_anterior = estado1;

    // Detección de flanco de subida sensor 2 (0 -> 1)
    if (estado2 == 1 && sensores[CAUDAL_ID_2].estado_anterior == 0) {
        sensores[CAUDAL_ID_2].pulsos_en_ventana++;
        sensores[CAUDAL_ID_2].pulsos_totales++;
    }
    sensores[CAUDAL_ID_2].estado_anterior = estado2;
}

void caudal_calcular_ventana(float tiempo_segundos)
{
    if (tiempo_segundos <= 0.0f) {
        tiempo_segundos = 1.0f;
    }

    for (int i = 0; i < NUM_CAUDALIMETROS; i++) {
        // Frecuencia en Hz = pulsos / segundos
        sensores[i].frecuencia_hz = (float)sensores[i].pulsos_en_ventana / tiempo_segundos;

        // Caudal en L/min = f / 7.5
        sensores[i].caudal_lpm = sensores[i].frecuencia_hz / CAUDAL_FACTOR_CALIBRACION;

        // Caudal en mL/s = (L/min * 1000) / 60
        sensores[i].caudal_mls = (sensores[i].caudal_lpm * 1000.0f) / 60.0f;

        // Volumen acumulado en Litros = pulsos_totales / 450
        sensores[i].volumen_litros = (float)sensores[i].pulsos_totales / CAUDAL_PULSOS_POR_LITRO;

        // Reiniciar conteo para la siguiente ventana
        sensores[i].pulsos_en_ventana = 0;
    }
}

void caudal_medir_bloqueante(float ventana_segundos)
{
    XTime tInicio, tActual;
    XTime ticks_espera = (XTime)((double)COUNTS_PER_SECOND * (double)ventana_segundos);

    // Reiniciar conteo en ventana
    sensores[CAUDAL_ID_1].pulsos_en_ventana = 0;
    sensores[CAUDAL_ID_2].pulsos_en_ventana = 0;

    XTime_GetTime(&tInicio);

    while (1) {
        u32 entradas = gpio_entrada_read_all();
        caudal_procesar_muestra(entradas);

        XTime_GetTime(&tActual);
        if ((tActual - tInicio) >= ticks_espera) {
            break;
        }
    }

    caudal_calcular_ventana(ventana_segundos);
}

float caudal_get_lpm(int sensor_id)
{
    if (sensor_id < 0 || sensor_id >= NUM_CAUDALIMETROS) return 0.0f;
    return sensores[sensor_id].caudal_lpm;
}

float caudal_get_mls(int sensor_id)
{
    if (sensor_id < 0 || sensor_id >= NUM_CAUDALIMETROS) return 0.0f;
    return sensores[sensor_id].caudal_mls;
}

float caudal_get_volumen_litros(int sensor_id)
{
    if (sensor_id < 0 || sensor_id >= NUM_CAUDALIMETROS) return 0.0f;
    return sensores[sensor_id].volumen_litros;
}

float caudal_get_frecuencia_hz(int sensor_id)
{
    if (sensor_id < 0 || sensor_id >= NUM_CAUDALIMETROS) return 0.0f;
    return sensores[sensor_id].frecuencia_hz;
}

u64 caudal_get_pulsos_totales(int sensor_id)
{
    if (sensor_id < 0 || sensor_id >= NUM_CAUDALIMETROS) return 0;
    return sensores[sensor_id].pulsos_totales;
}

void caudal_reset_volumen(int sensor_id)
{
    if (sensor_id == -1) {
        for (int i = 0; i < NUM_CAUDALIMETROS; i++) {
            sensores[i].pulsos_totales = 0;
            sensores[i].volumen_litros = 0.0f;
        }
    } else if (sensor_id >= 0 && sensor_id < NUM_CAUDALIMETROS) {
        sensores[sensor_id].pulsos_totales = 0;
        sensores[sensor_id].volumen_litros = 0.0f;
    }
}

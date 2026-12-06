#include "sensor_ultrasonico.h"
#include "gpio_system.h"
#include "config_pines.h"
#include "sleep.h"
#include "xiltimer.h"

// Factor acústico estándar: tiempo_us / 58.2 = cm
#define FACTOR_DISTANCIA_CM   58.2
#define TIMEOUT_MAX_CICLOS    1000000

void ultrasonico_init(void)
{
    // Asegurar que TRIG empiece en bajo
    gpio_salida_set_bit(MASK_SALIDA_TRIG, 0);
    usleep(20000); // 20 ms para estabilizar
}

int ultrasonico_medir(double *distancia_cm, double *tiempo_us)
{
    XTime tStart, tEnd;
    u64 tDelta;
    u32 timeout;

    // 1. Enviar pulso de disparo (TRIG) de 15 us
    gpio_salida_set_bit(MASK_SALIDA_TRIG, 1);
    usleep(15);
    gpio_salida_set_bit(MASK_SALIDA_TRIG, 0);

    // 2. Esperar a que ECHO pase a nivel ALTO
    timeout = 0;
    while ((gpio_entrada_read_all() & MASK_ENTRADA_ECHO) == 0) {
        timeout++;
        if (timeout > TIMEOUT_MAX_CICLOS) {
            return ULTRASONICO_ERR_TIMEOUT_START;
        }
    }

    // Capturar tiempo inicial
    XTime_GetTime(&tStart);

    // 3. Esperar a que ECHO vuelva a nivel BAJO
    timeout = 0;
    while ((gpio_entrada_read_all() & MASK_ENTRADA_ECHO) != 0) {
        timeout++;
        if (timeout > TIMEOUT_MAX_CICLOS) {
            return ULTRASONICO_ERR_TIMEOUT_END;
        }
    }

    // Capturar tiempo final
    XTime_GetTime(&tEnd);

    // 4. Calcula tiempo transcurrido y distancia
    tDelta = tEnd - tStart;
    *tiempo_us = ((double)tDelta * 1000000.0) / (double)COUNTS_PER_SECOND;
    *distancia_cm = (*tiempo_us) / FACTOR_DISTANCIA_CM;

    return ULTRASONICO_OK;
}

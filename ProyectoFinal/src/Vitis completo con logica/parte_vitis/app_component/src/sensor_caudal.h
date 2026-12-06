#ifndef SENSOR_CAUDAL_H
#define SENSOR_CAUDAL_H

#include "xil_types.h"

// Identificadores de los dos caudalímetros
#define CAUDAL_ID_1   0   // Sensor 1: Pin T15 - JD Pin 2
#define CAUDAL_ID_2   1   // Sensor 2: Pin P14 - JD Pin 3
#define NUM_CAUDALIMETROS 2

// Constantes nominales del sensor YF-S201
#define CAUDAL_FACTOR_CALIBRACION 7.5f    // f (Hz) = 7.5 * Q (L/min)
#define CAUDAL_PULSOS_POR_LITRO   450.0f  // ~450 pulsos equivalen a 1 Litro

// Inicializa las variables y estados de ambos sensores de flujo
void caudal_init(void);

// Detección de flancos no bloqueante (llamar periódicamente en bucle rápido)
void caudal_procesar_muestra(u32 reg_entradas);

// Calcula caudales instantáneos y acumula volúmenes según el tiempo transcurrido (en segundos)
void caudal_calcular_ventana(float tiempo_segundos);

// Realiza un muestreo bloqueante durante N segundos
void caudal_medir_bloqueante(float ventana_segundos);

// Funciones para consultar datos del sensor seleccionado
float caudal_get_lpm(int sensor_id);
float caudal_get_mls(int sensor_id);
float caudal_get_volumen_litros(int sensor_id);
float caudal_get_frecuencia_hz(int sensor_id);
u64 caudal_get_pulsos_totales(int sensor_id);

// Reinicia el contador de volumen acumulado de un sensor
void caudal_reset_volumen(int sensor_id);

#endif

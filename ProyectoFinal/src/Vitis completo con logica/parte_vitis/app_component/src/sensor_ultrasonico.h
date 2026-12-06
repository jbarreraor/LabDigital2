#ifndef SENSOR_ULTRASONICO_H
#define SENSOR_ULTRASONICO_H

#include "xil_types.h"

// Códigos de retorno de la función de medición
#define ULTRASONICO_OK                0
#define ULTRASONICO_ERR_TIMEOUT_START -1  // ECHO nunca subió a 1
#define ULTRASONICO_ERR_TIMEOUT_END   -2  // ECHO se quedó pegado en 1

// Inicializa el pin TRIG del ultrasonido en bajo
void ultrasonico_init(void);

// Realiza un ciclo de disparo y medición del pulso ECHO
// Retorna ULTRASONICO_OK en caso de éxito y actualiza distancia_cm y tiempo_us
int ultrasonico_medir(double *distancia_cm, double *tiempo_us);

#endif 
#ifndef ACTUADORES_H
#define ACTUADORES_H

#include "xil_types.h"

// Identificadores de los 2 relés configurados en Pmod JC
#define RELE_BOMBAS_PARALELO  1   // Bit 1: Pin W15 - JC Pin 2 (IN1 -> 2 Bombas en paralelo)
#define RELE_BOMBA_LLENADO    2   // Bit 2: Pin T11 - JC Pin 3 (IN2 -> Bomba de llenado del tanque)

// Lógica de módulo relé de 5V con optoacoplador (ACTIVO EN BAJO)
#define RELE_NIVEL_ENCENDER   0   // Poner en 0 activa el relé
#define RELE_NIVEL_APAGAR     1   // Poner en 1 desactiva el relé

// Inicializa ambos relés en estado APAGADO por seguridad
void actuadores_init(void);

// Control de Bombas (Relés) 
void bomba_encender(int rele_id);
void bomba_apagar(int rele_id);
void bomba_set(int rele_id, u8 encender);
u8   bomba_get_estado(int rele_id);
void bombas_apagar_todas(void);

#endif 

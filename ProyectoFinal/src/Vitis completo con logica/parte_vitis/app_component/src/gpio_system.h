#ifndef GPIO_SYSTEM_H
#define GPIO_SYSTEM_H

#include "xil_types.h"
#include "xgpio.h"
#include "config_pines.h"

// Inicializa el periférico AXI GPIO y configura las direcciones de los canales
int gpio_system_init(void);

// Escribe un nivel lógico (1 o 0) en una máscara de salida específica (Canal 1 - Pmod JC)
// Mantiene intactos el resto de los bits de salida
void gpio_salida_set_bit(u32 mask, u8 nivel);

// Alterna el estado de una salida
void gpio_salida_toggle_bit(u32 mask);

// Escribe directamente todo el registro de salidas (8 bits)
void gpio_salida_write_raw(u32 valor);

// Obtiene el estado actual almacenado en el registro de salidas
u32 gpio_salida_get_cache(void);

// Lee directamente todas las entradas (16 bits - Canal 2 - Pmod JD y JE)
u32 gpio_entrada_read_all(void);

// Lee el valor de un bit de entrada específico (retorna 1 o 0)
u8 gpio_entrada_read_bit(u32 mask);

#endif 

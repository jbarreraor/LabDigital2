#include "actuadores.h"
#include "gpio_system.h"
#include "config_pines.h"

// Estados lógicos de los 2 relés (1 = encendido, 0 = apagado)
static u8 estado_reles[3] = {0, 0, 0};

static u32 obtener_mascara_rele(int rele_id)
{
    switch (rele_id) {
        case RELE_BOMBAS_PARALELO: return MASK_SALIDA_BOMBAS_PARALELO;
        case RELE_BOMBA_LLENADO:   return MASK_SALIDA_BOMBA_LLENADO;
        default: return 0;
    }
}

void actuadores_init(void)
{
    // Relés activos en bajo
    gpio_salida_set_bit(MASK_SALIDA_BOMBAS_PARALELO, RELE_NIVEL_APAGAR);
    gpio_salida_set_bit(MASK_SALIDA_BOMBA_LLENADO, RELE_NIVEL_APAGAR);

    estado_reles[RELE_BOMBAS_PARALELO] = 0;
    estado_reles[RELE_BOMBA_LLENADO]   = 0;
}

void bomba_encender(int rele_id)
{
    u32 mask = obtener_mascara_rele(rele_id);
    if (mask != 0) {
        gpio_salida_set_bit(mask, RELE_NIVEL_ENCENDER);
        estado_reles[rele_id] = 1;
    }
}

void bomba_apagar(int rele_id)
{
    u32 mask = obtener_mascara_rele(rele_id);
    if (mask != 0) {
        gpio_salida_set_bit(mask, RELE_NIVEL_APAGAR);
        estado_reles[rele_id] = 0;
    }
}

void bomba_set(int rele_id, u8 encender)
{
    if (encender) {
        bomba_encender(rele_id);
    } else {
        bomba_apagar(rele_id);
    }
}

u8 bomba_get_estado(int rele_id)
{
    if (rele_id == RELE_BOMBAS_PARALELO || rele_id == RELE_BOMBA_LLENADO) {
        return estado_reles[rele_id];
    }
    return 0;
}

void bombas_apagar_todas(void)
{
    bomba_apagar(RELE_BOMBAS_PARALELO);
    bomba_apagar(RELE_BOMBA_LLENADO);
}

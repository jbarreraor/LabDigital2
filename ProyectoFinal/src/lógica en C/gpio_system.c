#include "gpio_system.h"
#include "xparameters.h"
#include "xil_printf.h"
#include "sleep.h"

static XGpio xgpio_inst;
static u32 salidas_cache = 0x00;

int gpio_system_init(void)
{
    int status;

    #if defined(XPAR_XGPIO_0_BASEADDR)
        status = XGpio_Initialize(&xgpio_inst, XPAR_XGPIO_0_BASEADDR);
    #elif defined(XPAR_AXI_GPIO_0_BASEADDR)
        status = XGpio_Initialize(&xgpio_inst, XPAR_AXI_GPIO_0_BASEADDR);
    #else
        status = XGpio_Initialize(&xgpio_inst, XPAR_AXI_GPIO_0_DEVICE_ID);
    #endif

    if (status != XST_SUCCESS) {
        xil_printf("[GPIO] Error al inicializar AXI GPIO!\r\n");
        return XST_FAILURE;
    }

    // Canal 1: 0x00 -> Configurado como 8 SALIDAS (Pmod JC)
    XGpio_SetDataDirection(&xgpio_inst, CANAL_SALIDAS, 0x00);

    // Canal 2: 0xFFFF -> Configurado como 16 ENTRADAS (Pmod JD y JE)
    XGpio_SetDataDirection(&xgpio_inst, CANAL_ENTRADAS, 0xFFFF);

    // Inicializar todas las salidas en nivel bajo (0)
    salidas_cache = 0x00;
    XGpio_DiscreteWrite(&xgpio_inst, CANAL_SALIDAS, salidas_cache);
    usleep(20000); // 20 ms de estabilización

    xil_printf("[GPIO] AXI GPIO inicializado correctamente (JC: Salidas | JD/JE: Entradas).\r\n");
    return XST_SUCCESS;
}

void gpio_salida_set_bit(u32 mask, u8 nivel)
{
    if (nivel) {
        salidas_cache |= mask;
    } else {
        salidas_cache &= ~mask;
    }
    XGpio_DiscreteWrite(&xgpio_inst, CANAL_SALIDAS, salidas_cache);
}

void gpio_salida_toggle_bit(u32 mask)
{
    salidas_cache ^= mask;
    XGpio_DiscreteWrite(&xgpio_inst, CANAL_SALIDAS, salidas_cache);
}

void gpio_salida_write_raw(u32 valor)
{
    salidas_cache = (valor & 0xFF);
    XGpio_DiscreteWrite(&xgpio_inst, CANAL_SALIDAS, salidas_cache);
}

u32 gpio_salida_get_cache(void)
{
    return salidas_cache;
}

u32 gpio_entrada_read_all(void)
{
    return XGpio_DiscreteRead(&xgpio_inst, CANAL_ENTRADAS);
}

u8 gpio_entrada_read_bit(u32 mask)
{
    u32 reg = XGpio_DiscreteRead(&xgpio_inst, CANAL_ENTRADAS);
    return ((reg & mask) != 0) ? 1 : 0;
}

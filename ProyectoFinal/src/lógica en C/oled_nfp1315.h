#ifndef OLED_NFP1315_H
#define OLED_NFP1315_H

#include "xil_types.h"

// Dimensiones de la pantalla OLED
#define OLED_ANCHO     128
#define OLED_ALTO      64
#define OLED_PAGINAS   8   

// Dirección I2C de escritura:
#define OLED_I2C_ADDR  0x78

// Inicializa la comunicación I2C por software (JC7=SCL, JC8=SDA) y configura la pantalla
void oled_init(void);

// Limpia el buffer interno (no borra la pantalla hasta llamar a oled_update)
void oled_clear(void);

// Envía todo el buffer interno hacia la pantalla OLED
void oled_update(void);

// Dibuja un texto en la columna x y página
void oled_print_str(u8 x, u8 pagina, const char *str);

// Dibuja o borra un pixel individual en (x, y)
void oled_draw_pixel(u8 x, u8 y, u8 color);

// Dibuja una línea horizontal
void oled_draw_hline(u8 x, u8 y, u8 ancho, u8 color);

// Dibuja una barra de progreso en la página indicada (ej. para nivel de tanque)
void oled_draw_bar(u8 x, u8 pagina, u8 ancho, u8 porcentaje);

// Invierte los colores de la pantalla (1 = fondo blanco, 0 = fondo negro)
void oled_invert(u8 invertir);

#endif 

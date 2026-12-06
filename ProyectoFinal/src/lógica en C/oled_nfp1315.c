#include "oled_nfp1315.h"
#include "gpio_system.h"
#include "config_pines.h"
#include "sleep.h"
#include "xiltimer.h"
#include <string.h>


#define I2C_DELAY_TICKS  90

static inline void i2c_delay(void)
{
    XTime t0, t1;
    XTime_GetTime(&t0);
    do {
        XTime_GetTime(&t1);
    } while ((t1 - t0) < I2C_DELAY_TICKS);
}

// Framebuffer de 128 x 64 pixeles (1024 bytes)
static u8 oled_buffer[OLED_ANCHO * OLED_PAGINAS];

// Fuente estándar ASCII 5x7 (desde espacio ' ' 0x20 hasta '~' 0x7E)
static const u8 font_5x7[95][5] = {
    {0x00, 0x00, 0x00, 0x00, 0x00}, // ' ' (0x20)
    {0x00, 0x00, 0x5F, 0x00, 0x00}, // '!'
    {0x00, 0x07, 0x00, 0x07, 0x00}, // '"'
    {0x14, 0x7F, 0x14, 0x7F, 0x14}, // '#'
    {0x24, 0x2A, 0x7F, 0x2A, 0x12}, // '$'
    {0x23, 0x13, 0x08, 0x64, 0x62}, // '%'
    {0x36, 0x49, 0x55, 0x22, 0x50}, // '&'
    {0x00, 0x05, 0x03, 0x00, 0x00}, // '''
    {0x00, 0x1C, 0x22, 0x41, 0x00}, // '('
    {0x00, 0x41, 0x22, 0x1C, 0x00}, // ')'
    {0x14, 0x08, 0x3E, 0x08, 0x14}, // '*'
    {0x08, 0x08, 0x3E, 0x08, 0x08}, // '+'
    {0x00, 0x50, 0x30, 0x00, 0x00}, // ','
    {0x08, 0x08, 0x08, 0x08, 0x08}, // '-'
    {0x00, 0x60, 0x60, 0x00, 0x00}, // '.'
    {0x20, 0x10, 0x08, 0x04, 0x02}, // '/'
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // '0'
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // '1'
    {0x42, 0x61, 0x51, 0x49, 0x46}, // '2'
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // '3'
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // '4'
    {0x27, 0x45, 0x45, 0x45, 0x39}, // '5'
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // '6'
    {0x01, 0x71, 0x09, 0x05, 0x03}, // '7'
    {0x36, 0x49, 0x49, 0x49, 0x36}, // '8'
    {0x06, 0x49, 0x49, 0x29, 0x1E}, // '9'
    {0x00, 0x36, 0x36, 0x00, 0x00}, // ':'
    {0x00, 0x56, 0x36, 0x00, 0x00}, // ';'
    {0x08, 0x14, 0x22, 0x41, 0x00}, // '<'
    {0x14, 0x14, 0x14, 0x14, 0x14}, // '='
    {0x00, 0x41, 0x22, 0x14, 0x08}, // '>'
    {0x02, 0x01, 0x51, 0x09, 0x06}, // '?'
    {0x32, 0x49, 0x79, 0x41, 0x3E}, // '@'
    {0x7E, 0x11, 0x11, 0x11, 0x7E}, // 'A'
    {0x7F, 0x49, 0x49, 0x49, 0x36}, // 'B'
    {0x3E, 0x41, 0x41, 0x41, 0x22}, // 'C'
    {0x7F, 0x41, 0x41, 0x22, 0x1C}, // 'D'
    {0x7F, 0x49, 0x49, 0x49, 0x41}, // 'E'
    {0x7F, 0x09, 0x09, 0x09, 0x01}, // 'F'
    {0x3E, 0x41, 0x49, 0x49, 0x7A}, // 'G'
    {0x7F, 0x08, 0x08, 0x08, 0x7F}, // 'H'
    {0x00, 0x41, 0x7F, 0x41, 0x00}, // 'I'
    {0x20, 0x40, 0x41, 0x3F, 0x01}, // 'J'
    {0x7F, 0x08, 0x14, 0x22, 0x41}, // 'K'
    {0x7F, 0x40, 0x40, 0x40, 0x40}, // 'L'
    {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // 'M'
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, // 'N'
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, // 'O'
    {0x7F, 0x09, 0x09, 0x09, 0x06}, // 'P'
    {0x3E, 0x41, 0x51, 0x21, 0x5E}, // 'Q'
    {0x7F, 0x09, 0x19, 0x29, 0x46}, // 'R'
    {0x46, 0x49, 0x49, 0x49, 0x31}, // 'S'
    {0x01, 0x01, 0x7F, 0x01, 0x01}, // 'T'
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, // 'U'
    {0x1F, 0x20, 0x40, 0x20, 0x1F}, // 'V'
    {0x3F, 0x40, 0x38, 0x40, 0x3F}, // 'W'
    {0x63, 0x14, 0x08, 0x14, 0x63}, // 'X'
    {0x07, 0x08, 0x70, 0x08, 0x07}, // 'Y'
    {0x61, 0x51, 0x49, 0x45, 0x43}, // 'Z'
    {0x00, 0x7F, 0x41, 0x41, 0x00}, // '['
    {0x02, 0x04, 0x08, 0x10, 0x20}, // '\'
    {0x00, 0x41, 0x41, 0x7F, 0x00}, // ']'
    {0x04, 0x02, 0x01, 0x02, 0x04}, // '^'
    {0x40, 0x40, 0x40, 0x40, 0x40}, // '_'
    {0x00, 0x01, 0x02, 0x04, 0x00}, // '`'
    {0x20, 0x54, 0x54, 0x54, 0x78}, // 'a'
    {0x7F, 0x48, 0x44, 0x44, 0x38}, // 'b'
    {0x38, 0x44, 0x44, 0x44, 0x20}, // 'c'
    {0x38, 0x44, 0x44, 0x48, 0x7F}, // 'd'
    {0x38, 0x54, 0x54, 0x54, 0x18}, // 'e'
    {0x08, 0x7E, 0x09, 0x01, 0x02}, // 'f'
    {0x0C, 0x52, 0x52, 0x52, 0x3E}, // 'g'
    {0x7F, 0x08, 0x04, 0x04, 0x78}, // 'h'
    {0x00, 0x44, 0x7D, 0x40, 0x00}, // 'i'
    {0x20, 0x40, 0x44, 0x3D, 0x00}, // 'j'
    {0x7F, 0x10, 0x28, 0x44, 0x00}, // 'k'
    {0x00, 0x41, 0x7F, 0x40, 0x00}, // 'l'
    {0x7C, 0x04, 0x18, 0x04, 0x78}, // 'm'
    {0x7C, 0x08, 0x04, 0x04, 0x78}, // 'n'
    {0x38, 0x44, 0x44, 0x44, 0x38}, // 'o'
    {0x7C, 0x14, 0x14, 0x14, 0x08}, // 'p'
    {0x08, 0x14, 0x14, 0x18, 0x7C}, // 'q'
    {0x7C, 0x08, 0x04, 0x04, 0x08}, // 'r'
    {0x48, 0x54, 0x54, 0x54, 0x20}, // 's'
    {0x04, 0x3F, 0x44, 0x40, 0x20}, // 't'
    {0x3C, 0x40, 0x40, 0x20, 0x7C}, // 'u'
    {0x1C, 0x20, 0x40, 0x20, 0x1C}, // 'v'
    {0x3C, 0x40, 0x30, 0x40, 0x3C}, // 'w'
    {0x44, 0x28, 0x10, 0x28, 0x44}, // 'x'
    {0x0C, 0x50, 0x50, 0x50, 0x3C}, // 'y'
    {0x44, 0x64, 0x54, 0x4C, 0x44}, // 'z'
    {0x00, 0x08, 0x36, 0x41, 0x00}, // '{'
    {0x00, 0x00, 0x7F, 0x00, 0x00}, // '|'
    {0x00, 0x41, 0x36, 0x08, 0x00}, // '}'
    {0x10, 0x08, 0x08, 0x10, 0x08}  // '~' (0x7E)
};

// FUNCIONES I2C
static void i2c_start(void)
{
    gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 1);
    gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 1);
    i2c_delay();
    gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 0); // Flanco de bajada con SCL en alto
    i2c_delay();
    gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 0);
    i2c_delay();
}

static void i2c_stop(void)
{
    gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 0);
    gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 1);
    i2c_delay();
    gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 1); // Flanco de subida con SCL en alto
    i2c_delay();
}

static void i2c_write_byte(u8 data)
{
    for (int i = 0; i < 8; i++) {
        if (data & 0x80) {
            gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 1);
        } else {
            gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 0);
        }
        i2c_delay();
        gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 1);
        i2c_delay();
        gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 0);
        i2c_delay();
        data <<= 1;
    }

    // 9no ciclo de reloj (ACK)
    // Se mantiene SDA en 0 mientras SCL oscila para evitar contención
    // eléctrica ya que el pin SDA en Vivado está configurado solo como salida
    gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 0);
    i2c_delay();
    gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 1);
    i2c_delay();
    gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 0);
    i2c_delay();
}

static void oled_write_cmd(u8 cmd)
{
    i2c_start();
    i2c_write_byte(OLED_I2C_ADDR);
    i2c_write_byte(0x00); // Byte de control: Co=0, D/C#=0 (Comando)
    i2c_write_byte(cmd);
    i2c_stop();
}

// DRIVER OLED NFP1315
void oled_init(void)
{
    // Reposar líneas I2C en alto
    gpio_salida_set_bit(MASK_SALIDA_OLED_SCL, 1);
    gpio_salida_set_bit(MASK_SALIDA_OLED_SDA, 1);
    usleep(100000); // 100 ms para que el OLED encienda tras alimentación

    // Secuencia de inicialización
    oled_write_cmd(0xAE); // Display OFF

    oled_write_cmd(0xD5); // Set Display Clock Divide Ratio / Oscillator Freq
    oled_write_cmd(0x80);

    oled_write_cmd(0xA8); // Set Multiplex Ratio (64 filas)
    oled_write_cmd(0x3F);

    oled_write_cmd(0xD3); // Set Display Offset
    oled_write_cmd(0x00);

    oled_write_cmd(0x40); // Set Display Start Line = 0

    oled_write_cmd(0x8D); // Habilitar Charge Pump interno (vital a 3.3V)
    oled_write_cmd(0x14);

    oled_write_cmd(0x20); // Memory Addressing Mode
    oled_write_cmd(0x00); // Horizontal Addressing Mode (ráfaga continua para 60 Hz)

    oled_write_cmd(0xA1); // Segment Re-map (columna 127 mapeada a SEG0)
    oled_write_cmd(0xC8); // COM Output Scan Direction (invertido vertical normal)

    oled_write_cmd(0xDA); // Set COM Pins Hardware Configuration
    oled_write_cmd(0x12);

    oled_write_cmd(0x81); // Set Contrast Control
    oled_write_cmd(0xCF);

    oled_write_cmd(0xD9); // Set Pre-charge Period
    oled_write_cmd(0xF1);

    oled_write_cmd(0xDB); // Set VCOMH Deselect Level
    oled_write_cmd(0x30);

    oled_write_cmd(0xA4); // Entire Display ON (resume to RAM content)
    oled_write_cmd(0xA6); // Normal Display (no invertido)
    oled_write_cmd(0x2E); // Desactivar scroll

    oled_clear();
    oled_update();

    oled_write_cmd(0xAF); // Display ON
}

void oled_clear(void)
{
    memset(oled_buffer, 0x00, sizeof(oled_buffer));
}

void oled_update(void)
{
    // Usamos el rango completo de la pantalla
    oled_write_cmd(0x21);
    oled_write_cmd(0x00);
    oled_write_cmd(OLED_ANCHO - 1);

    oled_write_cmd(0x22);
    oled_write_cmd(0x00);
    oled_write_cmd(OLED_PAGINAS - 1);

    // Enviar los 1024 bytes en una única ráfaga I2C continua
    i2c_start();
    i2c_write_byte(OLED_I2C_ADDR);
    i2c_write_byte(0x40); // Byte de control

    for (u16 i = 0; i < (OLED_ANCHO * OLED_PAGINAS); i++) {
        i2c_write_byte(oled_buffer[i]);
    }
    i2c_stop();
}

void oled_draw_pixel(u8 x, u8 y, u8 color)
{
    if (x >= OLED_ANCHO || y >= OLED_ALTO) {
        return;
    }

    u16 index = x + (y / 8) * OLED_ANCHO;
    u8 bit_mask = (1 << (y % 8));

    if (color) {
        oled_buffer[index] |= bit_mask;
    } else {
        oled_buffer[index] &= ~bit_mask;
    }
}

void oled_draw_hline(u8 x, u8 y, u8 ancho, u8 color)
{
    for (u8 i = 0; i < ancho; i++) {
        oled_draw_pixel(x + i, y, color);
    }
}

void oled_print_str(u8 x, u8 pagina, const char *str)
{
    if (pagina >= OLED_PAGINAS) {
        return;
    }

    u8 cursor_x = x;
    u16 base_offset = pagina * OLED_ANCHO;

    while (*str != '\0') {
        char c = *str;
        if (c < 0x20 || c > 0x7E) {
            c = ' ';
        }

        // Verificar si cabe el carácter (5 columnas + 1 espacio = 6 pixeles)
        if (cursor_x + 6 > OLED_ANCHO) {
            break;
        }

        u8 char_idx = (u8)(c - 0x20);
        for (u8 col = 0; col < 5; col++) {
            oled_buffer[base_offset + cursor_x + col] = font_5x7[char_idx][col];
        }
        oled_buffer[base_offset + cursor_x + 5] = 0x00; // Espacio entre letras

        cursor_x += 6;
        str++;
    }
}

void oled_draw_bar(u8 x, u8 pagina, u8 ancho, u8 porcentaje)
{
    if (pagina >= OLED_PAGINAS || ancho < 4) {
        return;
    }
    if (porcentaje > 100) {
        porcentaje = 100;
    }
    if (x + ancho > OLED_ANCHO) {
        ancho = OLED_ANCHO - x;
    }

    u16 offset = pagina * OLED_ANCHO + x;
    u8 relleno = (u8)(((u16)(ancho - 2) * porcentaje) / 100);

    // Borde izquierdo
    oled_buffer[offset] = 0x7E;
    for (u8 i = 1; i < ancho - 1; i++) {
        if (i <= relleno) {
            oled_buffer[offset + i] = 0x7E; // Barra llena
        } else {
            oled_buffer[offset + i] = 0x42; // Solo bordes superior e inferior
        }
    }
    // Borde derecho
    oled_buffer[offset + ancho - 1] = 0x7E;
}

void oled_invert(u8 invertir)
{
    oled_write_cmd(invertir ? 0xA7 : 0xA6);
}

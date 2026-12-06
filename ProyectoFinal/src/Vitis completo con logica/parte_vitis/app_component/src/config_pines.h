#ifndef CONFIG_PINES_H
#define CONFIG_PINES_H

#include "xparameters.h"


// CANALES DEL AXI GPIO
#define CANAL_SALIDAS     1   // Canal 1: Bus de 8 bits de salida (Pmod JC)
#define CANAL_ENTRADAS    2   // Canal 2: Bus de 16 bits de entrada (Pmod JD y JE)


// BITS DE SALIDA (Conector Pmod JC, 8 bits)

#define MASK_SALIDA_TRIG            (1 << 0)  // Bit 0: Pin V15 - JC Pin 1  (Ultrasonido TRIG)
#define MASK_SALIDA_BOMBAS_PARALELO (1 << 1)  // Bit 1: Pin W15 - JC Pin 2  (Relé 1 - IN1: 2 Bombas en paralelo)
#define MASK_SALIDA_BOMBA_LLENADO   (1 << 2)  // Bit 2: Pin T11 - JC Pin 3  (Relé 2 - IN2: Bomba llenado tanque)
// No hay Bit 3 porque se activan con el relé de los motores
#define MASK_SALIDA_OLED_SCL        (1 << 4)  // Bit 4: Pin W14 - JC Pin 7  (Pantalla OLED SCL / D0)
#define MASK_SALIDA_OLED_SDA        (1 << 5)  // Bit 5: Pin Y14 - JC Pin 8  (Pantalla OLED SDA / D1)
#define MASK_SALIDA_RESERVA_JC9     (1 << 6)  // Bit 6: Pin T12 - JC Pin 9  (Reserva)
#define MASK_SALIDA_RESERVA_JC10    (1 << 7)  // Bit 7: Pin U12 - JC Pin 10 (Reserva)

// BITS DE ENTRADA (Canal 2 - Conector Pmod JD, 8 bits inferiores)
#define MASK_ENTRADA_ECHO           (1 << 0)  // Bit 0: Pin T14 - JD Pin 1  (Ultrasonido ECHO)
#define MASK_ENTRADA_CAUDAL1        (1 << 1)  // Bit 1: Pin T15 - JD Pin 2  (Caudalímetro 1 YF-S201)
#define MASK_ENTRADA_CAUDAL2        (1 << 2)  // Bit 2: Pin P14 - JD Pin 3  (Caudalímetro 2 YF-S201)
#define MASK_ENTRADA_RESERVA_JD4    (1 << 3)  // Bit 3: Pin R14 - JD Pin 4  (Reserva)
#define MASK_ENTRADA_RESERVA_JD7    (1 << 4)  // Bit 4: Pin U14 - JD Pin 7  (Reserva)
#define MASK_ENTRADA_RESERVA_JD8    (1 << 5)  // Bit 5: Pin U15 - JD Pin 8  (Reserva)
#define MASK_ENTRADA_RESERVA_JD9    (1 << 6)  // Bit 6: Pin V17 - JD Pin 9  (Reserva)
#define MASK_ENTRADA_RESERVA_JD10   (1 << 7)  // Bit 7: Pin V18 - JD Pin 10 (Reserva)

// Bits 8 a 13 (Conector Pmod JE - Reservas: V12,W16,J15,H15,V13,U17)
#define MASK_ENTRADAS_JE_RESERVAS   (0x3F00)

// Bit 14: Pin P16 - BTN1 integrado en la Zybo Z7-10 (Botón RESET del sistema)
#define MASK_ENTRADA_BTN_RESET      (1 << 14)

// Bit 15: Pin K18 - BTN0 integrado en la Zybo Z7-10 (Botón LLENADO / inicio de llenado)
#define MASK_ENTRADA_BTN_LLENADO    (1 << 15)

// UMBRALES DEL SISTEMA FSM
// Porcentaje mínimo de diferencia (Q1-Q2)/Q1 para declarar FUGA (>=50%)
#define UMBRAL_FUGA_PORCENTAJE      50.0f

// Distancia en cm a la que el ultrasonido detecta el tanque LLENO.
// se puso lleno ≈ 1.7 cm de distancia al agua.
#define UMBRAL_NIVEL_LLENO_CM       1.7f

// Caudal mínimo (L/min) por debajo del cual se considera Q1 ≈ 0 y se omite
// el cálculo de fuga para evitar divisiones por cero o falsas alarmas.
#define UMBRAL_CAUDAL_MINIMO_LPM    0.05f

#endif // CONFIG_PINES_H

# ==============================================================================
# SALIDAS (gpio_salidas[7:0] -> Conector Pmod JC de la Zybo Z7-10)
# ==============================================================================
# JC Pin 1 (V15) -> Bit 0: Ultrasonido TRIG
set_property -dict { PACKAGE_PIN V15 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[0] }];

# JC Pin 2 (W15) -> Bit 1: Bomba 1 (Relé)
set_property -dict { PACKAGE_PIN W15 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[1] }];

# JC Pin 3 (T11) -> Bit 2: Bomba 2 (Relé)
set_property -dict { PACKAGE_PIN T11 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[2] }];

# JC Pin 4 (T10) -> Bit 3: Bomba 3 (Relé)
set_property -dict { PACKAGE_PIN T10 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[3] }];

# JC Pin 7 (W14) -> Bit 4: OLED SCL
set_property -dict { PACKAGE_PIN W14 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[4] }];

# JC Pin 8 (Y14) -> Bit 5: OLED SDA
set_property -dict { PACKAGE_PIN Y14 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[5] }];

# JC Pin 9 (T12) -> Bit 6: Salida libre / Reserva
set_property -dict { PACKAGE_PIN T12 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[6] }];

# JC Pin 10 (U12) -> Bit 7: Salida libre / Reserva
set_property -dict { PACKAGE_PIN U12 IOSTANDARD LVCMOS33 } [get_ports { gpio_salidas[7] }];


# ==============================================================================
# ENTRADAS (gpio_entradas[15:0] -> Conectores Pmod JD y JE de la Zybo Z7-10)
# ==============================================================================
# JD Pin 1 (T14) -> Bit 0: Ultrasonido ECHO
set_property -dict { PACKAGE_PIN T14 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[0] }];

# JD Pin 2 (T15) -> Bit 1: Caudalímetro 1 YF-S201 (Señal adaptada a 3.3V)
set_property -dict { PACKAGE_PIN T15 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[1] }];

# JD Pin 3 (P14) -> Bit 2: Caudalímetro 2 YF-S201 (Señal adaptada a 3.3V)
set_property -dict { PACKAGE_PIN P14 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[2] }];

# JD Pin 4 (R14) -> Bit 3: Entrada libre
set_property -dict { PACKAGE_PIN R14 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[3] }];

# JD Pin 7 (U14) -> Bit 4: Entrada libre
set_property -dict { PACKAGE_PIN U14 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[4] }];

# JD Pin 8 (U15) -> Bit 5: Entrada libre
set_property -dict { PACKAGE_PIN U15 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[5] }];

# JD Pin 9 (V17) -> Bit 6: Entrada libre
set_property -dict { PACKAGE_PIN V17 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[6] }];

# JD Pin 10 (V18) -> Bit 7: Entrada libre
set_property -dict { PACKAGE_PIN V18 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[7] }];

# Entradas 8 a 15 (Mapeadas a Pmod JE para completar los 16 bits del bus)
set_property -dict { PACKAGE_PIN V12 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[8] }];
set_property -dict { PACKAGE_PIN W16 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[9] }];
set_property -dict { PACKAGE_PIN J15 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[10] }];
set_property -dict { PACKAGE_PIN H15 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[11] }];
set_property -dict { PACKAGE_PIN V13 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[12] }];
set_property -dict { PACKAGE_PIN U17 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[13] }];
# BTN1 integrado en la Zybo Z7-10 (P16) -> Bit 14: BOTÓN RESET
set_property -dict { PACKAGE_PIN P16 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[14] }];

# BTN0 integrado en la Zybo Z7-10 (K18) -> Bit 15: BOTÓN LLENADO
set_property -dict { PACKAGE_PIN K18 IOSTANDARD LVCMOS33 } [get_ports { gpio_entradas[15] }];
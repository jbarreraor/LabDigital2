# Sistema de monitoreo y control de consumo de agua en hogares implementado en FPGA

Sistema de medición y control de agua para el consumo domestico, implementado en una FPGA Zybo Z7.

> **Asignatura / Curso:** Electrónica Digital II.  
> **Grupo / Integrantes:** Juan Esteban Barrera Ortiz, Andrés Herrrera Molina, Juan Sebastian Flores Payares, Luciano Manrique Medina 
> **Plataforma / Tarjeta:** Zybo Z7 
> **Herramientas:** Vivado, Vitis, Arduino.  

---

## Tabla de Contenidos
1. [Descripción](#1-descripción)
2. [Objetivos](#2-objetivos)
3. [Arquitectura](#3-arquitectura)
4. [Implementación](#4-implementación)
5. [Resultados](#5-resultados)
6. [Conclusiones](#6-conclusiones)

---

## 1. Descripción

El proyecto fue pensado como una solución al problema meteorologico denominado super niño, que afecta a los paises del Caribe suramericano, especialmente Colombia, donde su infraestructura energetica depende en una gran medida de la generación hidroelectrica, por ello se propuso un sistema que permita medir y controlar el abastecimiento de un hogar con el fin de reducir el desperdicio de agua y poder tener un control efectivo sobre la distribución  de agua.

### Funcionalidades principales
- Funcionalidad 1:Medir el nivel de tanque y caudal de una tuberia.

---

## 2. Objetivos

### Objetivo general

Diseñar e implementar en FPGA un prototipo para monitorear el consumo de agua y el nivel de almacenamiento en un hogar, capaz de detectar posibles fugas y realizar el corte automático del suministro.

### Objetivos específicos

- Medir diferentes variables del sistema, como el nivel del tanque, el caudal en distintos puntos del circuito hidráulico y el estado de las bombas de distribución, para identificar posibles fugas.

- Monitorear y reportar el nivel del tanque y los caudales registrados por los sensores, implementando una lógica de detección y alerta de fugas a partir de estas mediciones.

- Actuar ante la detección de fugas mediante alertas visuales y auditivas, además de controlar automáticamente las bombas de suministro para evitar la propagación de las fugas y reducir las pérdidas de agua.

---

## 3. Arquitectura


### 3.1 Arquitectura General y Diagrama de Bloques


- ** Diagrama de bloques** Este diagrama esta en la diapositiva 6 de la presentación del proyecto


### 3.2 Máquinas de Estados (FSM / ASM) y Diagramas de Flujo



- **Digrama FSM** `IDLE`, `INIT`, `PROCESS`, `DONE` 
- **Diagrama de flujo del software (Vitis):**
---

## 4. Implementación

La implementación del sistema se dividió en dos etapas, siguiendo un flujo de diseño hardware/software usando la tarjeta **Digilent Zybo Z7-10** con las herramientas **Vivado 2025.2** y **Vitis Unified IDE 2025.2**. En la primera etapa se construyó la plataforma de hardware usando el apartado de Block Design que ofrece Vivado, donde su uso es mucho más interactivo ya que como su nombre lo indica, es por bloques. En este apartado se definieron las líneas de entrada y salida hacia los periféricos externos; en la segunda etapa, se usó Vitis para escribir la lógica de todo el sistema de este proyecto (lectura de sensores, lógica de actuadores, programación de los botones de la FPGA, entre otros) usando el lenguaje C.

### 4.1 Hardware (Vivado / HDL)

El diseño de hardware se desarrolló en Vivado mediante **IP Integrator** (el proyecto está ubicado en [`src/Vivado/project_1`](src/Vivado/project_1/project_1.xpr)), utilizando el Block Design [`SR04M_ULTRA.bd`](src/Vivado/project_1/project_1.srcs/sources_1/bd/SR04M_ULTRA/SR04M_ULTRA.bd). La ventaja de usar eso es que a diferencia de los diseños puramente en RTL, en este proyecto no fue necesario implementar módulos personalizados en Verilog para temporización o manejo de periféricos, ya que el diagrama de bloques es justamente para conectar el sistema de procesamiento ARM con la lógica programable únicamente a través de un controlador GPIO de doble canal mapeado en memoria.

A continuación en la FIgura 1 se observa el diagrama de bloques final de la arquitectura:

![Arquitectura de hardware implementada en Vivado](img/arquitectura_vivado.jpeg)

*Figura 1. Diagrama de bloques de la arquitectura SoC implementada en Vivado mediante IP Integrator.*

En el bloque `axi_gpio_0` fue donde se definieron los pines GPIO a usar, al final se decidió separa los canales de entrada de los de salida, por lo que se configuró de la siguiente manera:

- **Canal 1 (`GPIO` / `gpio_io_o[7:0]`):** Configurado como bus de **8 bits de salida** (`C_ALL_OUTPUTS = 1`, `C_GPIO_WIDTH = 8`), conectado al puerto externo `gpio_salidas[7:0]` correspondiente a los pines ubicado en **Pmod JC**.

- **Canal 2 (`GPIO2` / `gpio2_io_i[15:0]`):** Configurado como bus de **16 bits de entrada** (`C_GPIO2_WIDTH = 16`), conectado al puerto externo `gpio_entradas[15:0]` correspondiente a los pines ubicado en **Pmod JD**.

Luego, ahí mismo en Vivado se generó automáticamente el archivo envolvente en Verilog [`SR04M_ULTRA_wrapper.v`](src/Vivado/project_1/project_1.gen/sources_1/bd/SR04M_ULTRA/hdl/SR04M_ULTRA_wrapper.v), el cual expone los puertos físicos `gpio_entradas[15:0]` y `gpio_salidas[7:0]` hacia los pines externos de la FPGA:

```verilog
module SR04M_ULTRA_wrapper
   (...,
    gpio_entradas,
    gpio_salidas);
  ...
  input [15:0]gpio_entradas;
  output [7:0]gpio_salidas;
```

#### Restricciones de pines (XDC)

La asignación física de los puertos del wrapper hacia los conectores Pmod y pulsadores de la tarjeta **Zybo Z7-10** se definió en el archivo [`restricciones.xdc`](src/restricciones.xdc) (también incluido dentro del proyecto de Vivado en [`src/Vivado/project_1/project_1.srcs/constrs_1/new/restricciones.xdc`](src/Vivado/project_1/project_1.srcs/constrs_1/new/restricciones.xdc)), tomando en cuenta que todos estos pines operan a 3.3V y por tanto todo lo que se fuera a conectar, debía de respetar ese limite.

A continuación en la tabla se observan los pines que se usaron, a qué corresponde y su función:

| Puerto / Bit | Pin FPGA | Recurso en la placa | Función en el sistema |
| :--- | :---: | :--- | :--- |
| `gpio_salidas[0]` | `V15` | Pmod JC Pin 1 | Señal de disparo `TRIG` del sensor ultrasónico |
| `gpio_salidas[1]` | `W15` | Pmod JC Pin 2 | Relé 1 (`IN1`): control de 2 bombas de flujo en paralelo (activo en bajo) |
| `gpio_salidas[2]` | `T11` | Pmod JC Pin 3 | Relé 2 (`IN2`): control de bomba de llenado del tanque (activo en bajo) |
| `gpio_salidas[3]` | `T10` | Pmod JC Pin 4 | Reservado |
| `gpio_salidas[4]` | `W14` | Pmod JC Pin 7 | Línea de reloj `SCL` (`D0`) de la pantalla OLED NFP1315 |
| `gpio_salidas[5]` | `Y14` | Pmod JC Pin 8 | Línea de datos `SDA` (`D1`) de la pantalla OLED NFP1315 |
| `gpio_salidas[6..7]` | `T12`, `U12` | Pmod JC Pines 9–10 | Salidas libres / reserva |
| `gpio_entradas[0]` | `T14` | Pmod JD Pin 1 | Señal `ECHO` del sensor ultrasónico adaptada a 3.3V con un level-shifter |
| `gpio_entradas[1]` | `T15` | Pmod JD Pin 2 | Pulsos del caudalímetro 1 `YF-S201` (señal adaptada con un level-shifter a 3.3 V) |
| `gpio_entradas[2]` | `P14` | Pmod JD Pin 3 | Pulsos del caudalímetro 2 `YF-S201` (señal adaptada con un level-shifter a 3.3 V) |
| `gpio_entradas[3..7]` | `R14`, `U14`, `U15`, `V17`, `V18` | Pmod JD Pines 4, 7–10 | Entradas libres / reserva |
| `gpio_entradas[8..13]` | `V12`, `W16`, `J15`, `H15`, `V13`, `U17` | Pmod JE | Entradas libres / reserva para completar el bus de 16 bits |
| `gpio_entradas[14]` | `P16` | `BTN1` (integrado) | Botón de `RESET` global del sistema |
| `gpio_entradas[15]` | `K18` | `BTN0` (integrado) | Botón de `LLENADO` (inicio de llenado del tanque) |

Luego se generó la síntesis, implementación y generación del *Bitstream*, y finalmente se exportó la plataforma de hardware al archivo [`SR04M_ag.xsa`](src/SR04M_ag.xsa) (con el bitstream incluido) para su integración en Vitis.

---

### 4.2 Software (Vitis)

La lógica en C de este apartado se encuentra en [`src/lógica en C/`](src/l%C3%B3gica%20en%20C/) para su fácil visualización y también está el proyecto completo de Vitis en [`src/Vitis completo con logica/parte_vitis/`](src/Vitis%20completo%20con%20logica/parte_vitis/).

A partir del archivo [`SR04M_ag.xsa`](src/SR04M_ag.xsa) se creó la plataforma *standalone* en **Vitis Unified IDE 2025.2** para el núcleo `ps7_cortexa9_0` (`platform`) junto con el componente de aplicación `app_component`. Cabe resaltar que el software fue estructurado de forma modular separando cada parte del mapeo de hardware, los controladores de cada periférico y la lógica de control principal.

#### Explicación estructura modular implementada

- [`config_pines.h`](src/l%C3%B3gica%20en%20C/config_pines.h): Acá se concentrán los identificadores de canal del `AXI GPIO` (`CANAL_SALIDAS = 1`, `CANAL_ENTRADAS = 2`), las máscaras de bits para cada sensor, actuador, línea I2C y pulsador, también se definen las constantes de umbral de la máquina de estados (`UMBRAL_FUGA_PORCENTAJE = 50.0f`, `UMBRAL_NIVEL_LLENO_CM = 1.7f` y `UMBRAL_CAUDAL_MINIMO_LPM = 0.05f`)
  
- [`gpio_system.h`](src/l%C3%B3gica%20en%20C/gpio_system.h) / [`gpio_system.c`](src/l%C3%B3gica%20en%20C/gpio_system.c): Aquí se configura el Canal 1 como 8 salidas (`0x00`) y el Canal 2 como 16 entradas (`0xFFFF`), inicializando todas las salidas en bajo. Además, se mantiene un registro espejo en memoria (`salidas_cache`) para que las funciones `gpio_salida_set_bit()` y `gpio_salida_toggle_bit()` actualicen únicamente el bit deseado sin sobrescribir el resto del puerto Pmod JC.
  
- [`sensor_ultrasonico.h`](src/l%C3%B3gica%20en%20C/sensor_ultrasonico.h) / [`sensor_ultrasonico.c`](src/l%C3%B3gica%20en%20C/sensor_ultrasonico.c): Implementa la lectura del nivel de agua mediante el sensor ultrasónico HC-SR04. El funcionamiento en general se basa en generar un pulso `TRIG` de `15 us` y medir la duración en alto del pulso `ECHO` utilizando el temporizador hardware del sistema con protección por *timeout* (`TIMEOUT_MAX_CICLOS = 1000000`) para evitar bloqueos ante fallos de lectura:

```c
tDelta = tEnd - tStart;
*tiempo_us = ((double)tDelta * 1000000.0) / (double)COUNTS_PER_SECOND;
*distancia_cm = (*tiempo_us) / FACTOR_DISTANCIA_CM; // FACTOR_DISTANCIA_CM = 58.2
```

- [`sensor_caudal.h`](src/l%C3%B3gica%20en%20C/sensor_caudal.h) / [`sensor_caudal.c`](src/l%C3%B3gica%20en%20C/sensor_caudal.c): Controla de manera no bloqueante los dos caudalímetros YF-S201 (`CAUDAL_ID_1` en `JD2` y `CAUDAL_ID_2` en `JD3`). En cada iteración, `caudal_procesar_muestra()` detecta flancos de subida (`0 -> 1`) para acumular pulsos de ventana y pulsos totales. También periódicamente, `caudal_calcular_ventana()` convierte dichos pulsos en frecuencia, caudal instantáneo y volumen acumulado utilizando las constantes nominales del sensor (`CAUDAL_FACTOR_CALIBRACION = 7.5f`, `CAUDAL_PULSOS_POR_LITRO = 450.0f`):

```c
sensores[i].frecuencia_hz = (float)sensores[i].pulsos_en_ventana / tiempo_segundos;
sensores[i].caudal_lpm = sensores[i].frecuencia_hz / CAUDAL_FACTOR_CALIBRACION;
sensores[i].caudal_mls = (sensores[i].caudal_lpm * 1000.0f) / 60.0f;
sensores[i].volumen_litros = (float)sensores[i].pulsos_totales / CAUDAL_PULSOS_POR_LITRO;
```

- [`actuadores.h`](src/l%C3%B3gica%20en%20C/actuadores.h) / [`actuadores.c`](src/l%C3%B3gica%20en%20C/actuadores.c): En este apartado se controlas los dos canales del módulo relé de 5 V con optoacoplador (`RELE_BOMBAS_PARALELO` y `RELE_BOMBA_LLENADO`), manejando su lógica activa en bajo (`RELE_NIVEL_ENCENDER = 0`, `RELE_NIVEL_APAGAR = 1`). Al iniciar con `actuadores_init()`, ambos relés quedan apagados por seguridad y se conserva el estado lógico de cada bomba para consulta desde la interfaz OLED y UART con el monitor serial.
- [`oled_nfp1315.h`](src/l%C3%B3gica%20en%20C/oled_nfp1315.h) / [`oled_nfp1315.c`](src/l%C3%B3gica%20en%20C/oled_nfp1315.c): Aquí se definió el driver gráfico para la pantalla OLED NFP1315 (`128 x 64` píxeles, de 8 páginas, y de dirección I2C `0x78`). Tambien se aclara que se usó I2C sobre los pines `JC7` (`SCL`) y `JC8` (`SDA`) con temporización basada en `XTime_GetTime()` (`I2C_DELAY_TICKS = 90`). Cabe destacar que durante el noveno ciclo de reloj (ACK) la línea `SDA` se mantiene en `0` mientras `SCL` oscila para proteger la FPGA y evitar contención eléctrica dado que el canal de salida en Vivado es unidireccional.
  
- [`main.c`](src/l%C3%B3gica%20en%20C/main.c): Este archivo es el que une todos los perífericos, la calibración inicial, la temporización no bloqueante y la máquina de estados finita (`EstadoSistema`).

#### Flujo de ejecución y lógica de control (`main.c`)

1. **Inicialización y calibración inicial:** Tras inicializar GPIO, sensores, actuadores y OLED, el sistema enciende las bombas de flujo en paralelo (`RELE_BOMBAS_PARALELO`) con la bomba de llenado apagada y se ejecuta una etapa de calibración de **10 segundos** (`CALIBRACION_SEG = 10`). Esos 10 segundos se usan para que se estabilicen las lecturas de los sensores de caudal ya que cuando recién se inicián, al no haber un flujo de agua constantante ya que las bombas de agua tambien se inicializan, los caudalímetro arrojan lecturas erroneas. Al finalizar la calibración, se reinician los acumuladores con `caudal_reset_volumen(-1)`.
2. **Planificación temporal no bloqueante:** Para no perder pulsos de los caudalímetros durante la ejecución de todo el sistema, en `main.c` se implementa una función `millis()` apoyada en `XTime_GetTime()`, que sirve como contador de tiempo sin bloquear todo el programa (así como funciona `millis()` cuando se programa en arduino) y ejecuta las tareas periódicas según sus intervalos configurados:
   - Primero se realiza la lectura del bus `gpio_entradas`, conteo de flancos en caudalímetros y detección de flanco ascendente en `BTN0` y `BTN1` en cada iteración del `while (1)`.
   - Luego se mide la distancia ultrasónica cada **80 ms** (`INTERVALO_DISTANCIA`).
   - Después se hace el cálculo de caudales y porcentaje de diferencia cada **200 ms** (`INTERVALO_CAUDAL`). Cuando `caudal2 > 0.0f`, se suma una compensación de `+3.0f` L/min sobre `caudal2` debido a que se observó que si bien la lectura de los sensores de caudal era lógica y reaccionaba a perturbaciones, pues la lectura de cada caudal tiene un factor de conversión, el cual no es exacto y por eso se le agregó manualmente una compensación. Finalmente se evalúa la diferencia porcentual solo si `caudal1 > UMBRAL_CAUDAL_MINIMO_LPM` (`0.05` L/min), evitando falsas alarmas o divisiones por cero:

```c
if (caudal1 > UMBRAL_CAUDAL_MINIMO_LPM) {
    diff_pct = ((caudal1 - caudal2) / caudal1) * 100.0f;
    if (diff_pct < 0.0f) diff_pct = 0.0f;
} else {
    diff_pct = 0.0f;
}
```

   - Se actualiza y lee por la consola UART (115200 baudios) y los datos se muestran tambien en la pantalla OLED (`mostrarPantalla()`, mostrando estado FSM, estado de bomba de llenado, distancia, `Q1`, `Q2`, porcentaje de fuga y volumen acumulado `Tot1`) cada **250 ms** (`INTERVALO_SERIAL`, `INTERVALO_PANTALLA`).
3. **Máquina de Estados Finita (FSM):** Controla las transiciones entre `ESTADO_NORMAL`, `ESTADO_FUGA_DETECTADA` y `ESTADO_LLENANDO`, además de un reinicio global mediante `BTN1`. Este apartado es el que maneja el funcionamiento de todo nuestro proyecto:

```c
if (pulso_btn_reset) {
    estado = ESTADO_NORMAL;
    bomba_encender(RELE_BOMBAS_PARALELO);
    bomba_apagar(RELE_BOMBA_LLENADO);
}
else {
    switch (estado) {
        case ESTADO_NORMAL:
            if (diff_pct >= UMBRAL_FUGA_PORCENTAJE) {
                bomba_apagar(RELE_BOMBAS_PARALELO); // Buzzer suena automáticamente
                bomba_apagar(RELE_BOMBA_LLENADO);
                estado = ESTADO_FUGA_DETECTADA;
            }
            break;

        case ESTADO_FUGA_DETECTADA:
            if (pulso_btn_llenado) {
                bomba_encender(RELE_BOMBA_LLENADO);
                estado = ESTADO_LLENANDO;
            }
            break;

        case ESTADO_LLENANDO:
            if (d >= 0.0 && d <= (double)UMBRAL_NIVEL_LLENO_CM) {
                bomba_apagar(RELE_BOMBA_LLENADO);
                bomba_encender(RELE_BOMBAS_PARALELO);
                estado = ESTADO_NORMAL;
            }
            break;
    }
}
```

Cuando se detecta una diferencia de caudal igual o superior al **50 %** (`UMBRAL_FUGA_PORCENTAJE`), el sistema detiene automáticamente las bombas de flujo y pasa a `ESTADO_FUGA_DETECTADA`; tras presionar `BTN0`, activa la bomba de llenado (`ESTADO_LLENANDO`) hasta que el sensor ultrasónico detecta el nivel lleno (`d <= 1.7 cm`), retornando automáticamente a `ESTADO_NORMAL`. En cualquier momento, `BTN1` permite hacer reset del sistema al estado normal.


## 5. Resultados

### 5.1 Video de Funcionamiento
- **Enlace al video:** 


## 6. Conclusiones



# Sistema de monitoreo y control de consumo de agua en hogares implementado en FPGA

Sistema de medición y control de agua para el consumo doméstico, implementado en una FPGA Zybo Z7.

> **Asignatura / Curso:** Electrónica Digital II.  
> **Grupo / Integrantes:** Juan Esteban Barrera Ortiz, Andrés Herrera Molina, Juan Sebastian Flores Payares, Luciano Manrique Medina 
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

El proyecto fue pensado como una solución al problema meteorológico denominado Súper Niño, que afecta a los países del Caribe suramericano, especialmente Colombia, donde su infraestructura energética depende en gran medida de la generación hidroeléctrica; por ello, se propuso un sistema que permita medir y controlar el abastecimiento de un hogar con el fin de reducir el desperdicio de agua y poder tener un control efectivo sobre la distribución de agua.

### Funcionalidades principales
- Funcionalidad 1: Medir el nivel del tanque y el caudal de una tubería.
- Funcionalidad 2: Comparar las distintas mediciones para lograr un monitoreo del consumo y fugas de agua.
- Funcionalidad 3: Tener control sobre las bombas de suministro y ofrecer información sobre el estado de estas.
- Funcionalidad 4: A partir de las mediciones, poder identificar si hay una posible fuga del sistema, esto mediante una medición diferencial.
- Funcionalidad 5: Generar alertas tanto visuales como auditivas que permitan dar a conocer al usuario que se detectó una fuga.
- Funcionalidad 6: Cortar el suministro de agua en caso de que se detecte una fuga.
- Funcionalidad 7: Poder controlar el llenado y el rellenado de los suministros de agua, manual y automáticamente.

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


![Diagrama de bloques del sistema completo: Hidráulico y eléctrico](img/Diagrama_de_bloques.jpeg)
*Figura 1. Diagrama de bloques del sistema completo: Hidráulico y eléctrico*


### 3.2 Máquinas de Estados (FSM / ASM) y Diagramas de Flujo



- **Diagrama FSM**

![Diagrama de máquina de estados.](img/Diagrama_FSM.jpeg)

*Figura 2. Diagrama de máquina de estados.*

- **Diagrama de flujo del software (Vitis):**

![Diagrama de bloques de flujo de software.](img/Diagrama_flujo.jpeg)

*Figura 3. Diagrama de bloques de flujo de software.*

---

## 4. Implementación

La implementación del sistema se dividió en dos etapas, siguiendo un flujo de diseño hardware/software usando la tarjeta **Digilent Zybo Z7-10** con las herramientas **Vivado 2025.2** y **Vitis Unified IDE 2025.2**. En la primera etapa se construyó la plataforma de hardware usando el apartado de Block Design que ofrece Vivado, donde su uso es mucho más interactivo ya que, como su nombre lo indica, es por bloques. En este apartado se definieron las líneas de entrada y salida hacia los periféricos externos; en la segunda etapa, se usó Vitis para escribir la lógica de todo el sistema de este proyecto (lectura de sensores, lógica de actuadores, programación de los botones de la FPGA, entre otros) usando el lenguaje C.

### 4.1 Hardware (Vivado / HDL)

El diseño de hardware se desarrolló en Vivado mediante **IP Integrator** (el proyecto está ubicado en [`src/Vivado/project_1`](src/Vivado/project_1/project_1.xpr)), utilizando el Block Design [`SR04M_ULTRA.bd`](src/Vivado/project_1/project_1.srcs/sources_1/bd/SR04M_ULTRA/SR04M_ULTRA.bd). La ventaja de usar eso es que, a diferencia de los diseños puramente en RTL, en este proyecto no fue necesario implementar módulos personalizados en Verilog para temporización o manejo de periféricos, ya que el diagrama de bloques es justamente para conectar el sistema de procesamiento ARM con la lógica programable únicamente a través de un controlador GPIO de doble canal mapeado en memoria.

A continuación, en la Figura 4 se observa el diagrama de bloques final de la arquitectura:

![Arquitectura de hardware implementada en Vivado](img/arquitectura_vivado.jpeg)

*Figura 4. Diagrama de bloques de la arquitectura SoC implementada en Vivado mediante IP Integrator.*

En el bloque `axi_gpio_0` fue donde se definieron los pines GPIO a usar; al final se decidió separar los canales de entrada de los de salida, por lo que se configuró de la siguiente manera:

- **Canal 1 (`GPIO` / `gpio_io_o[7:0]`):** Configurado como bus de **8 bits de salida** (`C_ALL_OUTPUTS = 1`, `C_GPIO_WIDTH = 8`), conectado al puerto externo `gpio_salidas[7:0]` correspondiente a los pines ubicados en **Pmod JC**.

- **Canal 2 (`GPIO2` / `gpio2_io_i[15:0]`):** Configurado como bus de **16 bits de entrada** (`C_GPIO2_WIDTH = 16`), conectado al puerto externo `gpio_entradas[15:0]` correspondiente a los pines ubicados en **Pmod JD**.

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

La asignación física de los puertos del wrapper hacia los conectores Pmod y pulsadores de la tarjeta **Zybo Z7-10** se definió en el archivo [`restricciones.xdc`](src/restricciones.xdc) (también incluido dentro del proyecto de Vivado en [`src/Vivado/project_1/project_1.srcs/constrs_1/new/restricciones.xdc`](src/Vivado/project_1/project_1.srcs/constrs_1/new/restricciones.xdc)), tomando en cuenta que todos estos pines operan a 3.3 V y, por tanto, todo lo que se fuera a conectar debía respetar ese límite.

A continuación, en la tabla se observan los pines que se usaron, a qué corresponden y su función:

| Puerto / Bit | Pin FPGA | Recurso en la placa | Función en el sistema |
| :--- | :---: | :--- | :--- |
| `gpio_salidas[0]` | `V15` | Pmod JC Pin 1 | Señal de disparo `TRIG` del sensor ultrasónico |
| `gpio_salidas[1]` | `W15` | Pmod JC Pin 2 | Relé 1 (`IN1`): control de 2 bombas de flujo en paralelo (activo en bajo) |
| `gpio_salidas[2]` | `T11` | Pmod JC Pin 3 | Relé 2 (`IN2`): control de bomba de llenado del tanque (activo en bajo) |
| `gpio_salidas[3]` | `T10` | Pmod JC Pin 4 | Reservado |
| `gpio_salidas[4]` | `W14` | Pmod JC Pin 7 | Línea de reloj `SCL` (`D0`) de la pantalla OLED NFP1315 |
| `gpio_salidas[5]` | `Y14` | Pmod JC Pin 8 | Línea de datos `SDA` (`D1`) de la pantalla OLED NFP1315 |
| `gpio_salidas[6..7]` | `T12`, `U12` | Pmod JC Pines 9–10 | Salidas libres / reserva |
| `gpio_entradas[0]` | `T14` | Pmod JD Pin 1 | Señal `ECHO` del sensor ultrasónico adaptada a 3.3 V con un level-shifter |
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

#### Explicación de la estructura modular implementada

- [`config_pines.h`](src/l%C3%B3gica%20en%20C/config_pines.h): Acá se concentran los identificadores de canal del `AXI GPIO` (`CANAL_SALIDAS = 1`, `CANAL_ENTRADAS = 2`), las máscaras de bits para cada sensor, actuador, línea I2C y pulsador, también se definen las constantes de umbral de la máquina de estados (`UMBRAL_FUGA_PORCENTAJE = 50.0f`, `UMBRAL_NIVEL_LLENO_CM = 1.7f` y `UMBRAL_CAUDAL_MINIMO_LPM = 0.05f`).
  
- [`gpio_system.h`](src/l%C3%B3gica%20en%20C/gpio_system.h) / [`gpio_system.c`](src/l%C3%B3gica%20en%20C/gpio_system.c): Aquí se configura el Canal 1 como 8 salidas (`0x00`) y el Canal 2 como 16 entradas (`0xFFFF`), inicializando todas las salidas en bajo. Además, se mantiene un registro espejo en memoria (`salidas_cache`) para que las funciones `gpio_salida_set_bit()` y `gpio_salida_toggle_bit()` actualicen únicamente el bit deseado sin sobrescribir el resto del puerto Pmod JC.
  
- [`sensor_ultrasonico.h`](src/l%C3%B3gica%20en%20C/sensor_ultrasonico.h) / [`sensor_ultrasonico.c`](src/l%C3%B3gica%20en%20C/sensor_ultrasonico.c): Implementa la lectura del nivel de agua mediante el sensor ultrasónico HC-SR04. El funcionamiento en general se basa en generar un pulso `TRIG` de `15 us` y medir la duración en alto del pulso `ECHO` utilizando el temporizador hardware del sistema con protección por *timeout* (`TIMEOUT_MAX_CICLOS = 1000000`) para evitar bloqueos ante fallos de lectura:

```c
tDelta = tEnd - tStart;
*tiempo_us = ((double)tDelta * 1000000.0) / (double)COUNTS_PER_SECOND;
*distancia_cm = (*tiempo_us) / FACTOR_DISTANCIA_CM; // FACTOR_DISTANCIA_CM = 58.2
```

- [`sensor_caudal.h`](src/l%C3%B3gica%20en%20C/sensor_caudal.h) / [`sensor_caudal.c`](src/l%C3%B3gica%20en%20C/sensor_caudal.c): Controla de manera no bloqueante los dos caudalímetros YF-S201 (`CAUDAL_ID_1` en `JD2` y `CAUDAL_ID_2` en `JD3`). En cada iteración, `caudal_procesar_muestra()` detecta flancos de subida (`0 -> 1`) para acumular pulsos de ventana y pulsos totales. También, periódicamente, `caudal_calcular_ventana()` convierte dichos pulsos en frecuencia, caudal instantáneo y volumen acumulado utilizando las constantes nominales del sensor (`CAUDAL_FACTOR_CALIBRACION = 7.5f`, `CAUDAL_PULSOS_POR_LITRO = 450.0f`):

```c
sensores[i].frecuencia_hz = (float)sensores[i].pulsos_en_ventana / tiempo_segundos;
sensores[i].caudal_lpm = sensores[i].frecuencia_hz / CAUDAL_FACTOR_CALIBRACION;
sensores[i].caudal_mls = (sensores[i].caudal_lpm * 1000.0f) / 60.0f;
sensores[i].volumen_litros = (float)sensores[i].pulsos_totales / CAUDAL_PULSOS_POR_LITRO;
```

- [`actuadores.h`](src/l%C3%B3gica%20en%20C/actuadores.h) / [`actuadores.c`](src/l%C3%B3gica%20en%20C/actuadores.c): En este apartado se controlan los dos canales del módulo relé de 5 V con optoacoplador (`RELE_BOMBAS_PARALELO` y `RELE_BOMBA_LLENADO`), manejando su lógica activa en bajo (`RELE_NIVEL_ENCENDER = 0`, `RELE_NIVEL_APAGAR = 1`). Al iniciar con `actuadores_init()`, ambos relés quedan apagados por seguridad y se conserva el estado lógico de cada bomba para consulta desde la interfaz OLED y UART con el monitor serial.
- [`oled_nfp1315.h`](src/l%C3%B3gica%20en%20C/oled_nfp1315.h) / [`oled_nfp1315.c`](src/l%C3%B3gica%20en%20C/oled_nfp1315.c): Aquí se definió el driver gráfico para la pantalla OLED NFP1315 (`128 x 64` píxeles, de 8 páginas, y de dirección I2C `0x78`). También se aclara que se usó I2C sobre los pines `JC7` (`SCL`) y `JC8` (`SDA`) con temporización basada en `XTime_GetTime()` (`I2C_DELAY_TICKS = 90`). Cabe destacar que durante el noveno ciclo de reloj (ACK) la línea `SDA` se mantiene en `0` mientras `SCL` oscila para proteger la FPGA y evitar contención eléctrica, dado que el canal de salida en Vivado es unidireccional.
  
- [`main.c`](src/l%C3%B3gica%20en%20C/main.c): Este archivo es el que une todos los periféricos, la calibración inicial, la temporización no bloqueante y la máquina de estados finita (`EstadoSistema`).

#### Flujo de ejecución y lógica de control (`main.c`)

1. **Inicialización y calibración inicial:** Tras inicializar GPIO, sensores, actuadores y OLED, el sistema enciende las bombas de flujo en paralelo (`RELE_BOMBAS_PARALELO`) con la bomba de llenado apagada y se ejecuta una etapa de calibración de **10 segundos** (`CALIBRACION_SEG = 10`). Esos 10 segundos se usan para que se estabilicen las lecturas de los sensores de caudal ya que, cuando recién se inician, al no haber un flujo de agua constante, ya que las bombas de agua también se inicializan, los caudalímetros arrojan lecturas erróneas. Al finalizar la calibración, se reinician los acumuladores con `caudal_reset_volumen(-1)`.
2. **Planificación temporal no bloqueante:** Para no perder pulsos de los caudalímetros durante la ejecución de todo el sistema, en `main.c` se implementa una función `millis()` apoyada en `XTime_GetTime()`, que sirve como contador de tiempo sin bloquear todo el programa (así como funciona `millis()` cuando se programa en Arduino) y ejecuta las tareas periódicas según sus intervalos configurados:
   - Primero se realiza la lectura del bus `gpio_entradas`, conteo de flancos en caudalímetros y detección de flanco ascendente en `BTN0` y `BTN1` en cada iteración del `while (1)`.
   - Luego se mide la distancia ultrasónica cada **80 ms** (`INTERVALO_DISTANCIA`).
   - Después se hace el cálculo de caudales y porcentaje de diferencia cada **200 ms** (`INTERVALO_CAUDAL`). Cuando `caudal2 > 0.0f`, se suma una compensación de `+3.0f` L/min sobre `caudal2` debido a que se observó que, si bien la lectura de los sensores de caudal era lógica y reaccionaba a perturbaciones, la lectura de cada caudal tiene un factor de conversión, el cual no es exacto y por eso se le agregó manualmente una compensación. Finalmente, se evalúa la diferencia porcentual solo si `caudal1 > UMBRAL_CAUDAL_MINIMO_LPM` (`0.05` L/min), evitando falsas alarmas o divisiones por cero:

```c
if (caudal1 > UMBRAL_CAUDAL_MINIMO_LPM) {
    diff_pct = ((caudal1 - caudal2) / caudal1) * 100.0f;
    if (diff_pct < 0.0f) diff_pct = 0.0f;
} else {
    diff_pct = 0.0f;
}
```

   - Se actualiza y lee por la consola UART (115200 baudios) y los datos se muestran también en la pantalla OLED (`mostrarPantalla()`, mostrando estado FSM, estado de bomba de llenado, distancia, `Q1`, `Q2`, porcentaje de fuga y volumen acumulado `Tot1`) cada **250 ms** (`INTERVALO_SERIAL`, `INTERVALO_PANTALLA`).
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

El desarrollo del proyecto permitió obtener un prototipo funcional de monitoreo y control del consumo de agua, integrando los diferentes sensores, actuadores y dispositivos de visualización mediante la tarjeta Zybo Z7-10.

Durante el desarrollo se realizaron diferentes pruebas individuales y de integración, con el propósito de verificar el funcionamiento de los componentes, identificar inconsistencias en las mediciones y ajustar los parámetros necesarios para la operación del sistema.


### 5.1 Video de Funcionamiento
- **[Ver video](https://youtu.be/gdgVUwPAqds)** 


### 5.2 Pruebas preliminares y validación de componentes

Inicialmente, se realizaron pruebas individuales de los sensores utilizando Arduino como plataforma de desarrollo. Esta etapa permitió conocer el comportamiento de cada componente, verificar las conexiones eléctricas, interpretar las señales generadas y comprobar su respuesta ante diferentes condiciones de operación, lo que nos permitió descartar errores al conectar a la FPGA.

Para los caudalímetros YF-S201, se verificó la generación de pulsos digitales y su relación con el flujo de agua, observando la variación de la frecuencia ante diferentes condiciones de circulación. Asimismo, se realizaron pruebas con el sensor ultrasónico para comprobar la variación de la distancia medida respecto al nivel de agua del tanque.

Una vez verificado el funcionamiento individual de los sensores, se trasladó la lógica de procesamiento y control a la tarjeta Zybo Z7-10. En la implementación definitiva, Arduino se mantuvo únicamente como buffer de las señales provenientes de los caudalímetros, mientras que el procesamiento de las mediciones, la toma de decisiones y el control del sistema fue realizado por medio del programa diseñado para la FPGA.

Esta metodología permitió realizar una integración progresiva de los componentes, facilitando la identificación de errores y reduciendo la complejidad de las pruebas durante la implementación final.

### 5.3 Integración y calibración del sistema

Durante las pruebas de integración se identificó que las mediciones de los sensores dependen tanto de sus características físicas como de las condiciones particulares del circuito hidráulico. Factores como la capacidad de las bombas, las dimensiones de las tuberías, la ubicación de los sensores y las características del tanque influyen directamente en las variables medidas.

En particular, se observaron diferencias entre las mediciones de los dos caudalímetros, incluso en condiciones normales de circulación. Por esta razón, fue necesario incorporar una compensación experimental de 3 L/min sobre la lectura del segundo caudalímetro cuando este registra un flujo diferente de cero.

Adicionalmente, se incorporó un periodo de estabilización inicial de 10 segundos, con el propósito de permitir que las bombas alcancen condiciones de funcionamiento más estables antes de habilitar la detección de fugas.

Es importante destacar que los parámetros que se establecieron para el diseño presentado no deben considerarse valores universales, ya que fueron establecidos de acuerdo con las características y condiciones de funcionamiento del prototipo desarrollado.

Para implementar el sistema en una instalación hidráulica diferente, sería necesario realizar una calibración previa que permita caracterizar los sensores, establecer las condiciones normales de circulación, determinar los niveles de almacenamiento y definir los umbrales de detección de fugas según las necesidades de la aplicación.

Por lo tanto, uno de los principales resultados del desarrollo fue identificar la importancia de contar con parámetros de control ajustables, que permitan adaptar el sistema a diferentes condiciones de operación sin modificar su estructura general.

### 5.4 Resultados funcionales del prototipo

La integración de los sensores, actuadores y módulos de procesamiento permitió establecer un sistema capaz de responder automáticamente ante diferentes condiciones del circuito hidráulico.

El prototipo permite monitorear simultáneamente los caudales y el nivel de almacenamiento, identificar diferencias significativas entre las mediciones y ejecutar acciones de control sobre las bombas. Además, la incorporación de alertas visuales y auditivas permite informar al usuario sobre las condiciones de operación y la presencia de posibles fugas.

La pantalla OLED y la comunicación UART facilitaron el seguimiento de las variables durante las pruebas, permitiendo observar las mediciones, identificar diferencias entre los sensores y verificar las transiciones de la máquina de estados.

En la siguiente tabla se resume el comportamiento funcional implementado en el sistema:

| Condición de operación | Bombas de circulación | Bomba de llenado | Estado del sistema |
| :--- | :---: | :---: | :--- |
| Estabilización inicial (10 s) | ON | OFF | INICIALIZACIÓN |
| Diferencia de caudal inferior al 50 % durante la operación normal | ON | OFF | NORMAL |
| Diferencia de caudal igual o superior al 50 % durante la operación normal | OFF | OFF | FUGA DETECTADA |
| Activación de `BTN0` después de una fuga | OFF | ON | LLENANDO |
| Distancia válida igual o inferior a 1.7 cm durante el llenado | ON | OFF | NORMAL |
| Activación de `BTN1` | ON | OFF | NORMAL |

La implementación de estas funcionalidades permite demostrar el alcance del prototipo como una alternativa para el monitoreo y control automatizado de sistemas de distribución de agua a pequeña escala.

### 5.5 Cumplimiento de los objetivos

A partir de las funcionalidades desarrolladas, se estableció la siguiente relación entre los objetivos planteados inicialmente y los resultados de la implementación:

| Objetivo planteado | Resultado de la implementación |
| :--- | :--- |
| Medición del nivel del tanque | Medición de la distancia entre el sensor ultrasónico y la superficie del agua. |
| Medición del caudal en diferentes puntos | Adquisición y procesamiento de las señales digitales de dos caudalímetros YF-S201. |
| Monitoreo del consumo de agua | Cálculo del caudal instantáneo y del volumen acumulado de agua que circula por los sensores. |
| Monitoreo del estado de las bombas | Registro del estado lógico de activación de los actuadores y visualización del estado de la bomba de llenado. |
| Detección de posibles fugas | Comparación porcentual de los caudales mediante un umbral configurable en el código. |
| Generación de alertas visuales y auditivas | Visualización del estado del sistema mediante la pantalla OLED y generación de una alerta sonora mediante el buzzer. |
| Corte automático del suministro | Desactivación automática de las bombas de circulación ante la detección de una posible fuga. |
| Control del almacenamiento de agua | Activación manual y desactivación automática de la bomba de llenado según el nivel establecido. |

De esta manera, el prototipo integra las funcionalidades propuestas en los objetivos iniciales, constituyendo una base para el desarrollo de sistemas de monitoreo y control de agua de mayor alcance.

### 5.6 Limitaciones y posibles mejoras

Aunque el prototipo desarrollado integra las funcionalidades planteadas, durante su implementación se identificaron diferentes aspectos que podrían mejorarse en futuras versiones del sistema:

- **Calibración de los sensores:** realizar una caracterización experimental más detallada de los caudalímetros, utilizando diferentes condiciones de flujo y mediciones de referencia para determinar factores de corrección más precisos.

- **Configuración de parámetros:** permitir que los umbrales de detección de fugas, los niveles de almacenamiento y los factores de calibración puedan modificarse directamente desde una interfaz de usuario, sin necesidad de modificar y recompilar el código fuente.

- **Medición del consumo real:** adaptar la distribución hidráulica y la ubicación de los sensores para diferenciar el volumen de agua recirculado del consumo neto de agua en una instalación doméstica.

- **Integración de los componentes:** incorporar una etapa dedicada de acondicionamiento de señales que permita prescindir de Arduino como buffer de los caudalímetros, obteniendo un sistema más compacto e independiente.

---

## 6. Conclusiones

- Se diseñó e implementó un prototipo de monitoreo y control del consumo de agua utilizando la tarjeta Zybo Z7-10, integrando sensores, actuadores y dispositivos de visualización mediante una arquitectura hardware/software desarrollada con Vivado y Vitis. El sistema permite monitorear las principales variables del circuito hidráulico y ejecutar acciones de control ante la detección de posibles fugas.

- Las pruebas individuales realizadas inicialmente mediante Arduino facilitaron la comprensión del funcionamiento de los sensores y permitieron identificar las características de sus señales antes de realizar su integración con la plataforma Zynq. Esta metodología de desarrollo progresivo facilitó la identificación de errores y la implementación definitiva del sistema.

- Durante el desarrollo se evidenció la importancia de realizar una calibración previa de los sensores y establecer los parámetros de control de acuerdo con las características particulares de la instalación hidráulica. Los umbrales de detección de fugas y de nivel de almacenamiento no deben considerarse valores universales, sino parámetros ajustables que permitan adaptar el sistema a diferentes condiciones de funcionamiento.

- La implementación de una máquina de estados finitos permitió organizar la lógica de control del prototipo, facilitando la automatización de las acciones sobre las bombas y la generación de alertas. Asimismo, el proyecto permitió aplicar diferentes conceptos estudiados durante el curso de Electrónica Digital II, como la detección de flancos, el manejo de registros, la temporización digital, los protocolos de comunicación y la integración entre el sistema de procesamiento y la lógica programable.

- Finalmente, el prototipo desarrollado constituye una aproximación al uso de sistemas embebidos y plataformas FPGA para el aprovechamiento eficiente de los recursos hídricos. Aunque existen aspectos por mejorar relacionados con la precisión de las mediciones, la sensibilidad de detección y la seguridad del sistema, su arquitectura modular permite incorporar nuevas funcionalidades y adaptar su funcionamiento a aplicaciones de mayor escala.

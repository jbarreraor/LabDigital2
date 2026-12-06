# Nombre del Proyecto

Breve subtítulo o resumen en una línea del sistema implementado.

> **Asignatura / Curso:** [Nombre del curso]  
> **Grupo / Integrantes:** [Nombre 1], [Nombre 2], [Nombre 3]  
> **Plataforma / Tarjeta:** [Ej. Digilent Basys 3 / Zybo Z7 / Nexys A7]  
> **Herramientas:** Vivado [Versión] · Vitis [Versión]

---

## Tabla de Contenidos
1. [Descripción](#1-descripción)
2. [Objetivos](#2-objetivos)
3. [Arquitectura](#3-arquitectura)
4. [Implementación](#4-implementación)
5. [Resultados](#5-resultados)
6. [Conclusiones](#6-conclusiones)
7. [Estructura del Repositorio](#7-estructura-del-repositorio)

---

## 1. Descripción

Describe el problema que resuelve el proyecto, el contexto de aplicación y una visión general de cómo funciona el sistema desarrollado (tanto a nivel de hardware como de software, si aplica).

### Funcionalidades principales
- **Funcionalidad 1:** Descripción breve.
- **Funcionalidad 2:** Descripción breve.
- **Funcionalidad 3:** Descripción breve.

---

## 2. Objetivos

### Objetivo General
- [Redactar el objetivo principal del proyecto.]

### Objetivos Específicos
- Diseñar e implementar la arquitectura hardware en [HDL / Vivado Block Design].
- Desarrollar las máquinas de estados / módulos de control necesarios ([FSM / ASM]).
- Integrar y programar la lógica de aplicación en **Vitis** (si aplica procesamiento embebido).
- Validar el funcionamiento integral del sistema sobre la tarjeta física mediante pruebas funcionales.

---

## 3. Arquitectura

Explica la organización general del sistema y cómo interactúan sus módulos. Incluye los diagramas correspondientes alojados en la carpeta de diagramas del repositorio.

### 3.1 Arquitectura General y Diagrama de Bloques
![Diagrama de Bloques](./diagramas/diagrama_bloques.png)

- **Bloque A:** Función e interfaces (entradas/salidas).
- **Bloque B:** Función e interfaces.
- **Interconexión / Bus:** (Ej. AXI4-Lite, señales de control, relojes).

### 3.2 Máquinas de Estados (FSM / ASM) y Diagramas de Flujo
*(Incluye los que correspondan a tu diseño)*

![Diagrama FSM](./diagramas/fsm.png)

- **Estados principales:** `IDLE`, `INIT`, `PROCESS`, `DONE` (ajusta según tu diseño).
- **Diagrama de flujo del software (Vitis):** ![Flujo SW](./diagramas/flujo_sw.png)

---

## 4. Implementación

Detalla cómo se construyó el sistema y los archivos necesarios para reproducir el diseño.

### 4.1 Hardware (Vivado / HDL)
- **Módulos desarrollados:** Lista y breve descripción de los archivos fuente (`.v`, `.sv`, `.vhd`).
- **Archivo de restricciones (`.xdc`):** Asignación de pines, relojes y estándares I/O (`impl/constraints.xdc`).
- **Configuración y exportación de hardware:** Archivo `.xsa` / bitstream (`.bit`) ubicado en `impl/`.

### 4.2 Software (Vitis)
- **Plataforma y BSP:** Descripción de los periféricos configurados.
- **Código fuente en Vitis:** Explicación de la lógica principal en C/C++ (`src/vitis/`), drivers utilizados e interrupciones o comunicaciones implementadas.

### 4.3 Pasos para reproducir el diseño
1. Clonar el repositorio:
   ```bash
   git clone https://github.com/usuario/repositorio.git
   ```
2. Abrir **Vivado** y cargar el proyecto o ejecutar el script/fuentes desde `src/hw/` junto con las restricciones en `impl/`.
3. Generar el *Bitstream* y exportar el hardware (`.xsa`) si se desea reconstruir desde cero.
4. Abrir **Vitis**, importar la plataforma usando el archivo `.xsa` y compilar el código fuente ubicado en `src/vitis/`.
5. Programar la FPGA y ejecutar la aplicación en la tarjeta.

---

## 5. Resultados

Presenta la validación del sistema, métricas obtenidas y la evidencia audiovisual solicitada.

### 5.1 Video de Funcionamiento
- **Enlace al video:** [Ver demostración del sistema](https://enlace-al-video-aqui) *(o archivo local en `./video/demo.mp4`)*
- **Funcionalidades mostradas:**
  - [00:00] Encendido y configuración inicial.
  - [00:30] Prueba de funcionalidad A.
  - [01:15] Prueba de funcionalidad B y casos límite.

### 5.2 Pruebas y Métricas del Sistema
| Prueba / Recurso | Resultado esperado / Disponible | Resultado obtenido / Utilización | Estado |
| :--- | :---: | :---: | :---: |
| Prueba funcional 1 | [Descripción] | [Observado] | ✅ |
| Prueba funcional 2 | [Descripción] | [Observado] | ✅ |
| LUTs utilizadas | [Total FPGA] | [Cantidad / %] | — |
| Flip-Flops (FF) | [Total FPGA] | [Cantidad / %] | — |
| BRAM / DSP (si aplica) | [Total FPGA] | [Cantidad / %] | — |

### 5.3 Evidencia visual (Opcional)
*(Capturas de simulación, ILA o montaje físico)*

---

## 6. Conclusiones

- **Conclusión 1:** Logros técnicos alcanzados respecto a los objetivos planteados.
- **Conclusión 2:** Dificultades encontradas durante la implementación en Vivado/Vitis y cómo se resolvieron.
- **Conclusión 3:** Posibles mejoras o trabajo futuro para escalar el diseño.

---

## 7. Estructura del Repositorio

Organización sugerida para cumplir con todos los entregables:

```text
├── README.md                 # Informe completo del proyecto
├── video/                    # Video de funcionamiento (o enlace en sección 5.1)
├── src/
│   ├── hw/                   # Código fuente HDL / diseño de bloques
│   └── vitis/                # Código fuente desarrollado en Vitis (C/C++)
├── diagramas/                # Arquitectura general, bloques, FSM, ASM y flujo
└── impl/                     # Restricciones (.xdc), configuración y exportación (.xsa / .bit)
```

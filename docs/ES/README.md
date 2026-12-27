<!-- doc-id: project-overview -->
<!-- language: ES -->
<!-- content-revision: 5 -->

# arduino-uno-cooperative

**Idioma:** [English](../EN/README.md) | [Português](../PT/README.md) | [Español](README.md)

Proyecto para Arduino Uno R3 / ATmega328P que explora la concurrencia
cooperativa sin RTOS, sin hilos y sin `TaskScheduler`. La aplicación mantiene
seis tareas independientes para los LED azules, tres pulsadores con antirrebote
no bloqueante, un LED verde, dos indicadores de actividad, un OLED SSD1306 de
diagnóstico, una TFT ILI9341 principal e instrumentación de tiempo y SRAM.

La simulación inicial está destinada a **Wokwi en el navegador**.

<!-- section: baseline-architecture -->
## Arquitectura base

<!-- BEGIN GENERATED: baseline-summary -->
| Propiedad | Valor canónico |
|---|---|
| Placa | Arduino Uno R3 |
| MCU / reloj | ATmega328P / 16 MHz |
| Tareas registradas | 11 |
| LED azules | D2–D7 (6) |
| Pulsadores | A0 / A1 / A2 |
| LED verde | D8 |
| LED de actividad de las pantallas | D12 |
| Latido del planificador | A3 |
| TFT | SPI por software: D9/D10/D11/D13 |
| OLED | I2C de hardware: A4/SDA, A5/SCL |
| UART | D0/RX, D1/TX |
| Bibliotecas | Adafruit GFX Library 1.12.6, Adafruit ILI9341 1.6.3, Adafruit BusIO 1.17.4, SSD1306Ascii 1.3.5 |
<!-- END GENERATED: baseline-summary -->

La tabla generada mantiene los datos actuales de placa, pines, buses, número de tareas y versiones de bibliotecas. Las políticas arquitectónicas siguen siendo manuales:

- C++ / framework Arduino;
- planificador cooperativo nativo y estático;
- ningún `delay()` durante la operación normal;
- ninguna asignación dinámica deliberada durante la operación normal.

<!-- section: documents -->
## Documentos

- [`technical-specification.md`](technical-specification.md) - requisitos y criterios de aceptación;
- [`architecture.md`](architecture.md) - organización del firmware y flujo de ejecución;
- [`pinout.md`](pinout.md) - asignación oficial de pines;
- [`scheduler.md`](scheduler.md) - funcionamiento del planificador nativo;
- [`displays.md`](displays.md) - TFT, OLED y estrategia de actualización;
- [`validation-checklist.md`](validation-checklist.md) - procedimiento de validación.

<!-- section: baseline-status -->
## Estado de la versión base

El proyecto mantiene deliberadamente una implementación legible e
instrumentable. Las optimizaciones agresivas de AVR, el uso de `TaskScheduler`,
el SPI de hardware con otra asignación de pines y las mediciones de tiempo más
elaboradas quedan como trabajo futuro, para poder compararlos con la versión
base. El watchdog y la marca máxima de uso de la pila se añadieron después; la
versión base original es el commit `306c274`.

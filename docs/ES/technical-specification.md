<!-- doc-id: technical-specification -->
<!-- language: ES -->
<!-- content-revision: 6 -->

# Especificación Técnica

<!-- section: purpose -->
## 1. Objetivo

`arduino-uno-cooperative` demuestra la concurrencia cooperativa en un Arduino
Uno R3 y conserva conceptos del proyecto `esp32-asyncio` sin intentar reproducir
el `asyncio` de MicroPython. Las restricciones del ATmega328P - 8 bits, 16 MHz y
solo 2 KiB de SRAM - forman parte del experimento.

<!-- section: baseline-principles -->
## 2. Principios de la versión base

1. No usar RTOS, hilos ni `TaskScheduler`.
2. No usar `delay()` en la operación normal.
3. Mantener seis tareas independientes para los LED azules.
4. Usar un planificador cooperativo nativo, estático y observable.
5. Tratar los tres pulsadores en una única tarea de lectura/antirrebote.
6. Evitar la asignación dinámica después de `setup()`.
7. Mantener el puerto serie como canal de diagnóstico autoritativo.
8. Dividir las operaciones gráficas en etapas cooperativas.
9. Instrumentar duración de callbacks, retraso, overruns, pasadas y SRAM.
10. Descartar las liberaciones perdidas en vez de ejecutar ráfagas de recuperación.
11. Reiniciar la placa con el watchdog de hardware si la aplicación se bloquea.

<!-- section: tasks -->
## 3. Tareas

<!-- BEGIN GENERATED: task-periods -->
| Tarea | Período nominal | Función |
|---|---:|---|
| blinkLed1 ... blinkLed6 | 125–4000 ms | seis LED independientes |
| scanButtons | 5 ms | lectura/antirrebote de tres pulsadores |
| sampleMetrics | 250 ms | consolidar métricas |
| serviceDisplays | 20 ms | pipeline incremental TFT/OLED |
| printStatus | 1000 ms | estado serie |
| schedulerHeartbeat | 100 ms | latido del planificador |

Total: **11 tareas**.
<!-- END GENERATED: task-periods -->

<!-- section: blue-led-intervals -->
## 4. Intervalos de los LED azules

Las seis tareas comparten el mismo período configurado y siguen siendo
independientes.

<!-- BEGIN GENERATED: blink-intervals -->
| Índice | Intervalo |
|---:|---:|
| 0 | 125 ms |
| 1 | 250 ms |
| 2 | 500 ms |
| 3 | 1000 ms |
| 4 | 2000 ms |
| 5 | 4000 ms |

Valor inicial: **500 ms**.
<!-- END GENERATED: blink-intervals -->

<!-- section: inputs-debounce -->
## 5. Entradas y antirrebote

Los valores operativos actuales se generan a partir de `config/runtime.json`,
`config/hardware.json` y `config/avr.json`:

<!-- BEGIN GENERATED: runtime-summary -->
| Propiedad de runtime | Valor canónico |
|---|---|
| Modo de entrada | INPUT_PULLUP |
| Pulsado / suelto | LOW / HIGH |
| Lectura de los pulsadores | 5 ms |
| Antirrebote | 30 ms |
| Repetición automática | desactivada |
| SRAM física | 2048 bytes |
| Objetivo de SRAM libre | >= 512 bytes |
| Mínimo de SRAM libre | >= 400 bytes |
| Baudios del puerto serie | 115200 |
| Período de estado serie | 1000 ms |
| Límite del watchdog | 1000 ms |
| Tiempo de dibujo por liberación | 3000 µs |
| UART | D0/RX, D1/TX |
<!-- END GENERATED: runtime-summary -->

El pulsador principal reacciona a los flancos de pulsación y de liberación. Los
pulsadores de intervalo reaccionan solo al flanco de pulsación; la política de
repetición automática indicada arriba sigue siendo la autoritativa.

<!-- section: displays -->
## 6. Pantallas

<!-- section: ili9341 -->
### ILI9341

Pantalla principal en orientación horizontal. Sus conexiones y geometría
canónicas se generan en [`displays.md`](displays.md). Muestra los gráficos de
`APP BUSY` y SRAM libre, las métricas, el estado de los pulsadores y una consola
circular de eventos.

<!-- section: ssd1306 -->
### SSD1306

Pantalla de diagnóstico compacta que usa la configuración canónica de I2C de
hardware generada en [`displays.md`](displays.md). `SSD1306Ascii` evita un
framebuffer de 1024 bytes.

<!-- section: metrics -->
## 7. Métricas

- **APP BUSY:** fracción de la ventana de muestreo consumida dentro de los
  callbacks instrumentados. No es el uso absoluto de CPU.
- **SRAM FREE:** estimación de la distancia entre heap y pila en el instante del
  muestreo.
- **RAM LOW:** menor cantidad de SRAM libre desde el arranque, medida con la
  marca máxima de uso de la pila. Incluye la profundidad alcanzada dentro de las
  bibliotecas y las interrupciones; por eso suele ser menor que `SRAM FREE`.
- **PASS/s:** pasadas del planificador por segundo.
- **MAX CALLBACK:** mayor duración observada de un callback.
- **MAX LATE:** mayor retraso observado entre la liberación y la ejecución.
- **OVR:** liberaciones perdidas y descartadas por la política de degradación.

<!-- section: sram -->
## 8. SRAM

El tamaño físico de la SRAM y los umbrales operativos de SRAM libre se generan
en el resumen de runtime de arriba. Por debajo del mínimo configurado, la
versión integrada no debe aceptarse sin una nueva revisión.

Deben evitarse `String`, `new`, `malloc`, los contenedores dinámicos y los
buffers gráficos grandes durante la operación normal.

<!-- section: communication -->
## 9. Comunicación

La velocidad de la UART y los pines reservados se generan en el resumen de
runtime de arriba. El monitor serie debe seguir funcionando aunque una pantalla
tenga limitaciones o no esté disponible.

<!-- section: acceptance-criteria -->
## 10. Criterios de aceptación

La versión base debe:

- compilar para Arduino Uno R3;
- ejecutar once tareas cooperativas;
- mantener los seis LED independientes;
- respetar los seis intervalos;
- mantener el antirrebote sin bloqueo;
- operar TFT, OLED y puerto serie simultáneamente;
- exponer todas las métricas previstas;
- mantener la SRAM por encima del umbral mínimo;
- seguir respondiendo con el intervalo de 125 ms;
- atravesar el desbordamiento del reloj modular sin fallos;
- mantenerse estable en una prueba integrada prolongada.

<!-- section: future-work -->
## 11. Trabajo futuro

Quedan abiertos: `TaskScheduler`, AceRoutine, SPI de hardware con otra
asignación de pines, prioridades, jitter por tarea, persistencia en EEPROM y otras optimizaciones específicas de
AVR. El acceso directo a `PORT` ya está implementado en `avr_fast_io.h` para los
LED azules, los pulsadores y el latido.

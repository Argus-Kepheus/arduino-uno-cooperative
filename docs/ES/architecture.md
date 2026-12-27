<!-- doc-id: architecture -->
<!-- language: ES -->
<!-- content-revision: 6 -->

# Arquitectura del Firmware

<!-- section: overview -->
## Visión general

El firmware tiene un único flujo físico de ejecución. `loop()` llama
continuamente a `scheduler.execute()`, que recorre una tabla estática de tareas
y ejecuta solo los callbacks listos.

```text
loop()
  |
  v
CooperativeScheduler::execute()
  |
  +-- blinkLed1 ... blinkLed6
  +-- scanButtons
  +-- sampleMetrics
  +-- serviceDisplays
  +-- printStatus
  +-- schedulerHeartbeat
```

Ninguna tarea tiene pila propia y ninguna tarea normal expropia a otra. Las
interrupciones que usa internamente el core de Arduino siguen existiendo para
recursos como la temporización y la UART, pero no constituyen la arquitectura de
la aplicación.

<!-- section: layers -->
## Capas

- **Aplicación (`sketch.ino`)**: inicialización, composición y lógica funcional.
- **Planificación (`cooperative_scheduler.h`)**: liberaciones, llamada a los
  callbacks, retraso, overruns y pasadas.
- **Entradas (`button_debounce.h`)**: antirrebote y eventos de flanco.
- **Instrumentación (`metrics.h`)**: APP BUSY, SRAM, PASS/s, MAX CALLBACK,
  MAX LATE y OVR.
- **Memoria (`stack_monitor.h`)**: llena la SRAM libre con un patrón al arrancar y
  cuenta lo que la pila nunca sobrescribió.
- **Recuperación (`watchdog.h`)**: watchdog de hardware, renovado una vez por
  pasada del planificador.
- **Presentación**: `display_activity.h`, `oled_status.h` y `tft_dashboard.h`.
- **Configuración canónica**: `config/*.json` contiene los datos de hardware,
  runtime, AVR y toolchain; los headers generados exponen solo los valores de
  compilación que necesita el firmware.
- **Frontera de compilación**: `tools/build_firmware.py` prepara un sketch de
  Arduino válido en un directorio temporal y genera un perfil aislado con
  versiones fijas antes de invocar Arduino CLI.
- **Pruebas automatizadas en el host**: `tests/` ejecuta regresiones de CPython
  solo con la biblioteca estándar para los generadores, los contratos semánticos
  de la documentación y las fronteras del código fuente.
- **Integración continua**: `.github/workflows/repository-validation.yml`
  ejecuta las verificaciones de los artefactos generados, las pruebas en el
  host, la validación del repositorio y una compilación real y aislada para
  Arduino Uno. El workflow es solo manual (`workflow_dispatch`).

<!-- section: blue-leds -->
## Independencia de los seis LED

Los seis callbacks `blinkLed1` ... `blinkLed6` están separados deliberadamente.
Una única tarea que actualizara todos los LED sería más compacta, pero quitaría
del experimento la observación de seis entidades temporales independientes.

<!-- section: display-pipeline -->
## Pipeline de las pantallas

`serviceDisplays` no redibuja toda la interfaz en una sola llamada. Cuando
aparece una nueva muestra de métricas, el firmware la congela en
`displaySnapshot` y reparte la actualización en etapas:

```text
0 APP BUSY graph
1 SRAM graph
2 TFT status row
3 TFT resource row
4 TFT timing row
5 OLED diagnostic
```

La muestra se considera mostrada solo después de todas las etapas. Así se evita
mezclar valores de muestras distintas en una misma actualización visual.

<!-- section: event-console -->
## Consola de eventos

Los eventos usan una cola circular de tamaño fijo. Si la cola está llena, se
descarta el evento más antiguo. No se usan `String`, `malloc` ni listas
dinámicas.

<!-- section: fault-isolation -->
## Aislamiento de fallos

La ausencia del OLED no debe impedir el funcionamiento de los LED, los
pulsadores, el planificador, la TFT o el puerto serie. El puerto serie sigue
siendo el canal principal de diagnóstico.

Si un callback nunca retorna, el watchdog de hardware reinicia la placa. Se activa
al final de `setup()`, porque el dibujo inicial de la TFT tarda varios segundos,
más que el límite. Por lo tanto, un fallo durante `setup()` no queda cubierto.
Después del reinicio, el puerto serie muestra `Restarted by the watchdog`; el
bootloader del Uno puede borrar la causa del reset y, en ese caso, el mensaje no
aparece.

<!-- section: evolution-policy -->
## Política de evolución

La versión base prioriza la claridad, la observabilidad, el bajo uso de SRAM y
las compilaciones reproducibles. La raíz conserva `sketch.ino` por
compatibilidad con Wokwi, mientras que Arduino CLI compila un sketch temporal
cuyo archivo principal tiene el mismo nombre que su carpeta, como exige la
especificación de sketches de Arduino.

Las versiones del core/plataforma y de las bibliotecas están fijadas en
`config/toolchain.json`. Las optimizaciones agresivas de runtime se mantienen
separadas para permitir comparaciones futuras con esta versión base.

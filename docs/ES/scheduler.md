<!-- doc-id: scheduler -->
<!-- language: ES -->
<!-- content-revision: 3 -->

# Planificador Cooperativo

<!-- section: model -->
## Modelo

Cada tarea es un callback `void callback()`. El planificador comprueba el
instante de liberación, llama a la función, mide su duración y calcula la
siguiente liberación. Las tareas no tienen pilas propias y los callbacks no se
expropian entre sí.

<!-- section: compact-descriptor -->
## Estructura compacta

```cpp
struct Task {
    TaskCallback callback;
    TickMs nextRunMs;
    uint16_t periodMs;
};
```

<!-- BEGIN GENERATED: scheduler-summary -->
| Contrato | Valor canónico |
|---|---|
| Capacidad | 11 |
| Tick | uint16_t / 16 bits |
| Rango modular | 65536 ms |
| Medio rango con signo | 32768 ms |
| Mayor período configurado | 4000 ms |
| Política de planificación | tasa fija |
| Política de liberaciones perdidas | descartar liberaciones perdidas; no ejecutar ráfagas de recuperación |
<!-- END GENERATED: scheduler-summary -->

<!-- section: modular-clock -->
## Reloj modular de 16 bits

El planificador usa los bits inferiores de `millis()` representados por el
contrato de tick generado. Las comparaciones usan una diferencia modular con
signo, lo que permite atravesar el desbordamiento sin detener el sistema
mientras se respete la regla de medio rango resumida arriba.

<!-- section: fixed-rate -->
## Tasa fija

La siguiente liberación se calcula a partir del instante planificado y no del
final del callback:

```text
next = scheduled + period
```

Esto evita la deriva acumulativa.

<!-- section: overrun-policy -->
## Overrun

Si el callback termina demasiado tarde y una o más liberaciones quedaron en el
pasado, el planificador las descarta, incrementa `OVR` y avanza a una liberación
futura. No ejecuta ráfagas de recuperación.

<!-- section: period-changes -->
## Cambio de período

Al cambiar el período de los LED azules, la fracción restante del ciclo actual
se escala al nuevo período. Así, un cambio intencional de velocidad no se
interpreta como un retraso artificial.

<!-- section: instrumentation -->
## Instrumentación

El planificador registra:

- tiempo total de callbacks por ventana;
- número de pasadas;
- callback más largo;
- mayor retraso;
- cantidad de liberaciones perdidas.

<!-- section: registration-order -->
## Orden de registro

<!-- BEGIN GENERATED: registration-order -->
| ID de la tarea | Callback |
|---:|---|
| 0 | blinkLed1 |
| 1 | blinkLed2 |
| 2 | blinkLed3 |
| 3 | blinkLed4 |
| 4 | blinkLed5 |
| 5 | blinkLed6 |
| 6 | scanButtons |
| 7 | sampleMetrics |
| 8 | serviceDisplays |
| 9 | printStatus |
| 10 | schedulerHeartbeat |
<!-- END GENERATED: registration-order -->

El rango inicial de tareas de los LED azules es deliberadamente aritmético, lo
que evita una tabla separada de identificadores.

<!-- section: callback-rules -->
## Reglas de los callbacks

Los callbacks deben retornar rápidamente, no llamar a `delay()`, no esperar de
forma activa y dividir las operaciones largas en etapas cooperativas.

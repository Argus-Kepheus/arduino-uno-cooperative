# Arduino Uno Cooperative

[English](README.md) · [Português](README.pt-BR.md) · **Español**

![Circuito simulado: Arduino Uno R3, seis LED azules, LED verde, tres pulsadores, LED naranja de actividad de las pantallas, LED amarillo de latido del planificador, OLED SSD1306 y TFT ILI9341](report/figures/front-cover.png)

Multitarea cooperativa en un Arduino Uno R3 (ATmega328P) sin RTOS, hilos ni
`delay()`. Un pequeño planificador estático escrito en C++ ejecuta 11 tareas a
ritmos diferentes, en 2 KiB de SRAM, y mide sus propios tiempos mientras funciona.

El proyecto nació de [`esp32-asyncio`](https://github.com/Argus-Kepheus/esp32-asyncio),
que explora la misma idea con MicroPython y `asyncio` en un ESP32.

**Pruébelo en el navegador, sin ningún hardware:** <https://wokwi.com/projects/472743544463123457>

<!-- section: highlights -->
## Qué muestra

- Seis tareas de LED independientes, con un intervalo común que cambia durante la
  ejecución.
- Tres pulsadores con antirrebote no bloqueante.
- Un panel en la TFT ILI9341 y un OLED SSD1306 actualizados en pequeñas etapas,
  para que el dibujo no retenga las demás tareas durante un redibujado completo.
- Métricas en vivo en las dos pantallas y en el puerto serie: tiempo ocupado, SRAM
  libre, pasadas del planificador por segundo, callback más largo, retraso y
  liberaciones perdidas.
- Reinicio automático con el watchdog de hardware si una tarea nunca retorna.
- Funcionamiento correcto cuando el reloj de 16 bits en milisegundos se desborda.

<!-- section: reuse -->
## Qué puede reutilizar

Todo está dedicado al dominio público (CC0). Puede copiar cualquier parte en su
proyecto, incluso comercial, sin pedir autorización ni dar crédito.

| Si necesita | Copie |
|---|---|
| Un planificador cooperativo | `cooperative_scheduler.h`, `avr_contracts.h`, `project_config.h` |
| Antirrebote de pulsadores no bloqueante | `button_debounce.h` (ningún otro archivo del proyecto) |
| Mínimo real de SRAM libre (marca máxima de la pila) | `stack_monitor.h` (ningún otro archivo del proyecto) |
| Reinicio automático después de un bloqueo | `watchdog.h`, `project_config.h` |
| Métricas de ejecución | `metrics.h`, `stack_monitor.h` y los tres archivos del planificador |
| Pruebas aisladas de cada parte del circuito | los sketches de [`diagnostics/`](diagnostics/README.md) |

Un sketch completo que usa solo el planificador:

```cpp
#include "cooperative_scheduler.h"

CooperativeScheduler scheduler;

void blink() { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); }
void report() { Serial.println(scheduler.maxLateMs()); }

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  scheduler.add(blink, 500);    // every 500 ms
  scheduler.add(report, 1000);  // every 1000 ms
}

void loop() { scheduler.execute(); }
```

La capacidad es de 11 tareas; para ajustarla, cambie `SCHEDULER_MAX_TASKS` en su
copia de `avr_contracts.h`. Los períodos deben ser menores que 32768 ms. Una tarea
debe retornar rápidamente, porque la siguiente solo empieza cuando ella termina.

<!-- section: quick-start -->
## Inicio rápido

1. Abra la [simulación en Wokwi](https://wokwi.com/projects/472743544463123457) e iníciela. Para usar un
   proyecto propio, importe `diagram.json`, `sketch.ino`, los archivos `.h` y
   `libraries.txt` en un proyecto de Arduino Uno.
2. Pulse el pulsador principal: el LED verde permanece encendido mientras lo
   mantenga pulsado.
3. Use los otros dos pulsadores para disminuir o aumentar el intervalo de los seis
   LED azules.
4. Observe las métricas en la TFT, el OLED y el monitor serie (115200 baud).

Para hardware real, siga la [asignación de pines](docs/ES/pinout.md).

<!-- section: documentation -->
## Documentación

La documentación completa está disponible en [inglés](docs/EN/README.md),
[portugués](docs/PT/README.md) y [español](docs/ES/README.md):

- [Especificación técnica](docs/ES/technical-specification.md)
- [Arquitectura del firmware](docs/ES/architecture.md)
- [Planificador cooperativo](docs/ES/scheduler.md)
- [Pantallas](docs/ES/displays.md)
- [Asignación de pines](docs/ES/pinout.md)
- [Lista de validación](docs/ES/validation-checklist.md)

También hay un [informe técnico en portugués](report/relatorio.pdf) (PDF).

<!-- section: layout -->
## Estructura del repositorio

| Ruta | Contenido |
|---|---|
| `sketch.ino` y `*.h` | Firmware Arduino/C++ |
| `config/` | Configuración canónica de hardware, runtime, AVR y toolchain |
| `project_config.h`, `avr_contracts.h` | Headers generados; edite `config/` en su lugar |
| `diagram.json` | Circuito de Wokwi |
| `libraries.txt` | Lista generada de bibliotecas de Wokwi |
| `tools/` | Generadores, validador y compilación reproducible |
| `diagnostics/` | Sketches manuales para el simulador o una placa real |
| `tests/` | Pruebas automatizadas que se ejecutan en la computadora |
| `docs/` | Documentación en inglés, portugués y español |
| `report/` | Informe técnico (LaTeX y PDF) |
| `roadmap/` | Mejoras planificadas |

<!-- section: build -->
## Compilación reproducible

Las versiones de Arduino CLI, del core AVR y de las bibliotecas están fijadas en
`config/toolchain.json`. Con esa versión de Arduino CLI instalada:

```text
python tools/build_firmware.py
```

El resultado va a `build/`, y `sketch.ino` permanece sin cambios.

<!-- section: checks -->
## Verificaciones y pruebas

Los scripts y las pruebas usan solo la biblioteca estándar de Python:

```text
python -m unittest discover -s tests -p "test_*.py" -v
python tools/validate_repository.py
```

Comprueban la configuración, los archivos generados, los contratos del firmware,
el circuito y la coherencia entre los tres idiomas. El workflow de GitHub Actions
`.github/workflows/repository-validation.yml` ejecuta las mismas verificaciones y
compila el firmware; se inicia solo de forma manual (`workflow_dispatch`).

Estas verificaciones no demuestran el comportamiento en Wokwi ni en una placa
real. Para eso, use la [lista de validación](docs/ES/validation-checklist.md).

<!-- section: limitations -->
## Limitaciones

- El acceso rápido a los puertos está validado solo para el ATmega328P.
- Las tareas son cooperativas: una tarea lenta retrasa a todas las demás.
- El código prioriza la legibilidad y la observabilidad sobre el rendimiento
  máximo. Vea el [trabajo futuro](docs/ES/technical-specification.md#11-trabajo-futuro).

<!-- section: license -->
## Licencia

[CC0 1.0 Universal](LICENSE): dominio público, sin garantía.

<!-- section: roadmap -->
## Roadmap

Las refactorizaciones y mejoras planificadas están en [`roadmap/`](roadmap/README.md).

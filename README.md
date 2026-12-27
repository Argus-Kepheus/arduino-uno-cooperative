# Arduino Uno Cooperative

**English** · [Português](README.pt-BR.md) · [Español](README.es.md)

![Simulated circuit: Arduino Uno R3, six blue LEDs, green LED, three push buttons, orange display-activity LED, yellow scheduler heartbeat LED, SSD1306 OLED and ILI9341 TFT](report/figures/front-cover.png)

Cooperative multitasking on an Arduino Uno R3 (ATmega328P) without an RTOS,
threads, or `delay()`. A small static scheduler written in C++ runs 11 tasks at
different rates within 2 KiB of SRAM and measures its own timing while it runs.

The project grew out of [`esp32-asyncio`](https://github.com/Argus-Kepheus/esp32-asyncio),
which explores the same idea with MicroPython and `asyncio` on an ESP32.

**Try it in the browser, with no hardware:** <https://wokwi.com/projects/472743544463123457>

<!-- section: highlights -->
## What it shows

- Six independent LED tasks whose shared interval changes while they run.
- Three push buttons with non-blocking debounce.
- An ILI9341 TFT dashboard and an SSD1306 OLED updated in small stages, so that
  drawing does not hold up the other tasks for a full redraw.
- Live metrics on both displays and on the serial port: busy time, free SRAM,
  scheduler passes per second, longest callback, lateness, and missed releases.
- Automatic restart by the hardware watchdog if a task never returns.
- Correct operation when the 16-bit millisecond clock wraps around.

<!-- section: reuse -->
## What you can reuse

Everything is dedicated to the public domain (CC0), so you can copy any part into
your own project, including commercial ones, without asking or giving credit.

| If you need | Copy |
|---|---|
| A cooperative scheduler | `cooperative_scheduler.h`, `avr_contracts.h`, `project_config.h` |
| Non-blocking button debounce | `button_debounce.h` (no other project files) |
| Real minimum of free SRAM (stack high-water mark) | `stack_monitor.h` (no other project files) |
| Automatic restart after a hang | `watchdog.h`, `project_config.h` |
| Runtime metrics | `metrics.h`, `stack_monitor.h` and the three scheduler files |
| Isolated tests for each part of the circuit | the sketches in [`diagnostics/`](diagnostics/README.md) |

A complete sketch that uses only the scheduler:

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

The capacity is 11 tasks; change `SCHEDULER_MAX_TASKS` in your copy of
`avr_contracts.h` to adjust it. Periods must be shorter than 32768 ms. A task must
return quickly, because the next one starts only after it finishes.

<!-- section: quick-start -->
## Quick start

1. Open the [Wokwi simulation](https://wokwi.com/projects/472743544463123457) and start it. To use your own
   project, import `diagram.json`, `sketch.ino`, the `.h` files and
   `libraries.txt` into an Arduino Uno project.
2. Press the main button to turn on the green LED while it is held.
3. Use the other two buttons to shorten or lengthen the interval of the six blue
   LEDs.
4. Watch the metrics on the TFT, the OLED, and the serial monitor (115200 baud).

For real hardware, follow the [pin assignment](docs/EN/pinout.md).

<!-- section: documentation -->
## Documentation

The full documentation is available in [English](docs/EN/README.md),
[Portuguese](docs/PT/README.md) and [Spanish](docs/ES/README.md):

- [Technical specification](docs/EN/technical-specification.md)
- [Firmware architecture](docs/EN/architecture.md)
- [Cooperative scheduler](docs/EN/scheduler.md)
- [Displays](docs/EN/displays.md)
- [Pin assignment](docs/EN/pinout.md)
- [Validation checklist](docs/EN/validation-checklist.md)

There is also a [technical report in Portuguese](report/relatorio.pdf) (PDF).

<!-- section: layout -->
## Repository layout

| Path | Contents |
|---|---|
| `sketch.ino` and `*.h` | Arduino/C++ firmware |
| `config/` | Canonical hardware, runtime, AVR and toolchain configuration |
| `project_config.h`, `avr_contracts.h` | Generated headers; edit `config/` instead |
| `diagram.json` | Wokwi circuit |
| `libraries.txt` | Generated Wokwi library list |
| `tools/` | Generators, validator and reproducible build |
| `diagnostics/` | Manual sketches for the simulator or a real board |
| `tests/` | Automated tests that run on the computer |
| `docs/` | Documentation in English, Portuguese and Spanish |
| `report/` | Technical report (LaTeX and PDF) |
| `roadmap/` | Planned improvements |

<!-- section: build -->
## Reproducible build

The Arduino CLI, AVR core and library versions are pinned in
`config/toolchain.json`. With that Arduino CLI version installed:

```text
python tools/build_firmware.py
```

Output goes to `build/`, and `sketch.ino` stays unchanged.

<!-- section: checks -->
## Checks and tests

The scripts and tests use only the Python standard library:

```text
python -m unittest discover -s tests -p "test_*.py" -v
python tools/validate_repository.py
```

They check the configuration, the generated files, the firmware contracts, the
circuit, and the consistency of the three languages. The GitHub Actions workflow
`.github/workflows/repository-validation.yml` runs the same checks and compiles
the firmware; it is started only by hand (`workflow_dispatch`).

These checks do not prove behavior on Wokwi or on a real board. For that, use the
[validation checklist](docs/EN/validation-checklist.md).

<!-- section: limitations -->
## Limitations

- The fast port access is validated only for the ATmega328P.
- Tasks are cooperative: a slow task delays all the others.
- The code favors readability and observability over maximum performance. See
  [future work](docs/EN/technical-specification.md#11-future-work).

<!-- section: license -->
## License

[CC0 1.0 Universal](LICENSE): public domain, with no warranty.

<!-- section: roadmap -->
## Roadmap

Planned refactorings and improvements are listed in [`roadmap/`](roadmap/README.md).

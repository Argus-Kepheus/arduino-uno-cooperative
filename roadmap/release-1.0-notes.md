# Notes for release 1.0

Added: 2026-12-27. Draft; the maintainer approves the version and the text before
publishing. Update the measurements if the Wokwi run gives different values.

Suggested tag: `v1.0.0`. Suggested title: Arduino Uno Cooperative 1.0.

## Text

First stable release: cooperative multitasking on an Arduino Uno R3 without an
RTOS or `delay()`.

- Static scheduler written in C++ with 11 tasks, fixed-rate timing and correct
  operation when the millisecond clock wraps around.
- Six independent LED tasks and three push buttons with non-blocking debounce.
- ILI9341 TFT dashboard and SSD1306 OLED, drawn in small units so that the longest
  task takes about 7 ms in simulation.
- Live metrics on the displays and the serial port: busy time, free SRAM, passes
  per second, longest callback, lateness and missed releases.
- Smallest free SRAM since startup, measured from the stack high-water mark.
- Hardware watchdog that restarts the board if a task never returns.
- Documentation in English, Portuguese and Spanish, and a Wokwi simulation.

The firmware uses about 70% of the flash and leaves about 960 bytes of SRAM free.
Each part can be reused separately; the README lists the files to copy. License:
CC0 1.0 (public domain).

Known limitations: tasks are cooperative, so a slow task delays the others; the
watchdog does not cover the first seconds of `setup()`; the fast port access is
validated only for the ATmega328P.

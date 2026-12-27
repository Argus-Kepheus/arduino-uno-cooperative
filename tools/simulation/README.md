# Firmware simulator

`uno_simulator.c` runs the compiled firmware on a simulated ATmega328P with
[simavr](https://github.com/buserror/simavr). It produced the measurements in
[`roadmap/context.md`](../../roadmap/context.md). It is a manual tool: CI and the
repository validator do not run it.

It prints the serial output with timestamps, presses the main button, measures how
long the green LED takes to answer, and saves the TFT image. The TFT model decodes
the software SPI signals. The OLED model only acknowledges I2C, so the OLED image is
not checked. Times on Wokwi or on a real board may differ.

## Build

On Debian or Ubuntu:

```text
sudo apt-get install gcc libsimavr-dev libelf-dev
gcc -O2 tools/simulation/uno_simulator.c -o build/uno_simulator -lsimavr -lelf -lm
```

## Use

Compile the firmware first with `python tools/build_firmware.py`. The `.elf` file is
written to `build/integrated/`.

```text
build/uno_simulator FIRMWARE.elf --seconds 60 --press --screen build/screen.ppm
```

| Option | Effect |
|---|---|
| `--seconds N` | Simulated time; the default is 30 |
| `--press` | Presses and releases the main button from second 8 |
| `--no-oled` | Simulates a missing OLED |
| `--bootloader FILE.hex` | Starts through a bootloader, as a real Uno does |
| `--screen FILE.ppm` | Saves the final TFT image |

The Uno bootloader is `bootloaders/optiboot/optiboot_atmega328.hex` in the Arduino
AVR core.

## Watchdog test

1. Temporarily add this line at the start of `schedulerHeartbeat()` in
   `sketch.ino`:

   ```cpp
   if (millis() > 8000UL) { for (;;) {} }
   ```

2. Compile and simulate 14 seconds. `System starting` must appear twice.
3. Repeat with `cli();` before the loop, to test a hang with interrupts disabled.
4. Remove the line. Do not commit it.

## Compiling without the Arduino package server

Where `downloads.arduino.cc` is blocked, Arduino CLI can still compile with the
core and the libraries cloned from GitHub at the versions in
`config/toolchain.json`:

- put the core in `USER_DIR/hardware/arduino/avr` and the libraries in
  `USER_DIR/libraries`, and set `directories.user` to `USER_DIR`;
- run `python tools/build_firmware.py --prepare-only` and copy the staged sketch
  without `sketch.yaml`;
- compile it with `--fqbn arduino:avr:uno`, pointing the build properties
  `compiler.path` to a system `avr-gcc` and `runtime.tools.ctags.path` to a build of
  [`arduino/ctags`](https://github.com/arduino/ctags). On recent systems, rename
  `__unused__` in the ctags source before compiling it.

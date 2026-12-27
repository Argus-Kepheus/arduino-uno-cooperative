<!-- doc-id: architecture -->
<!-- language: EN -->
<!-- content-revision: 8 -->

# Firmware Architecture

<!-- section: overview -->
## Overview

The firmware has one physical execution flow. `loop()` continuously calls
`scheduler.execute()`, which scans a static task table and invokes only ready
callbacks.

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

Tasks have no private stacks and normal tasks do not preempt one another.
Interrupts used internally by the Arduino core still support facilities such as
timekeeping and UART, but they are not the application architecture.

<!-- section: layers -->
## Layers

- **Application (`sketch.ino`)**: initialization, composition, functional logic.
- **Scheduling (`cooperative_scheduler.h`)**: releases, callbacks, lateness,
  overruns, and pass counters.
- **Inputs (`button_debounce.h`)**: debouncing and edge events.
- **Instrumentation (`metrics.h`)**: APP BUSY, SRAM, PASS/s, MAX CALLBACK,
  MAX LATE, and OVR.
- **Memory (`stack_monitor.h`)**: fills the free SRAM with a pattern at startup
  and counts what the stack never overwrote.
- **Recovery (`watchdog.h`)**: hardware watchdog, fed once per scheduler pass.
- **Presentation**: `display_activity.h`, `oled_status.h`, `tft_dashboard.h`.
- **Canonical configuration**: `config/*.json` owns hardware, runtime, AVR and
  toolchain facts; generated headers expose only compile-time values needed by
  the firmware.
- **Build boundary**: `tools/build_firmware.py` stages a specification-compliant
  Arduino sketch and renders an isolated pinned build profile before invoking
  Arduino CLI.
- **Automated host tests**: `tests/` runs standard-library CPython regressions
  for generators, semantic documentation contracts and source boundaries.
- **Continuous integration**: `.github/workflows/repository-validation.yml`
  executes generated-artifact checks, host tests, repository validation and a
  real profile-isolated Arduino Uno compilation. The workflow is manual only
  (`workflow_dispatch`).

<!-- section: blue-leds -->
## Six independent LEDs

The six callbacks `blinkLed1` ... `blinkLed6` intentionally remain separate.
A single task could update all LEDs more compactly, but would remove the
observation of six independent timing entities from the experiment.

<!-- section: display-pipeline -->
## Display pipeline

`serviceDisplays` draws in units of one character, one graph column or one OLED
row. In each release it draws units until the time budget in
`config/runtime.json` is spent, then returns so that the other tasks can run.
When a new metric sample appears, the firmware freezes it in `displaySnapshot`
and goes through these stages:

```text
STAGE_BUSY_GRAPH  one column of the APP BUSY graph
STAGE_RAM_GRAPH   one column of the SRAM graph
STAGE_FIELDS      nine numeric fields, one character at a time
STAGE_OLED        eight OLED rows, one row at a time
```

Unchanged fields are skipped. The sample is marked displayed only after all
stages complete, avoiding mixed samples on the same visual update. One event line
may be drawn between two samples, so the console and the metrics cannot hold back
each other.

<!-- section: event-console -->
## Event console

Events use a fixed-size circular queue. If full, the oldest event is dropped.
No `String`, `malloc`, or dynamic lists are used.

<!-- section: fault-isolation -->
## Fault isolation

A missing OLED must not prevent LEDs, buttons, scheduler, TFT, or serial from
operating. Serial remains the primary diagnostic path.

If a callback never returns, the hardware watchdog restarts the board. It is
enabled at the end of `setup()`, because drawing the initial TFT screen takes
several seconds, longer than the timeout. A failure during `setup()` is therefore
not covered. After the restart, the serial port shows
`Restarted by the watchdog`, unless a bootloader clears the reset cause first. The
Uno bootloader in the Arduino core does so: the board recovers, but the message
does not appear.

<!-- section: evolution-policy -->
## Evolution policy

The baseline favors clarity, observability, low SRAM use and reproducible
builds. The root keeps `sketch.ino` for Wokwi compatibility, while Arduino CLI
compilation occurs from a temporary staged sketch whose primary filename
matches its folder as required by the Arduino sketch specification.

Core/platform and library versions are pinned in `config/toolchain.json`.
Aggressive runtime optimizations remain separate so future implementations can
be compared against this baseline.

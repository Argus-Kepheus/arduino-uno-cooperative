# Context for continuing this project

Written: 2026-12-27. Read this first when picking up the pending items.
Update it when a decision changes; delete it when it no longer helps.

## Goal

The maintainer wants people anywhere in the world who look for cooperative
multitasking on an Arduino Uno to find this repository and reuse the work
instead of repeating the tests.

## Done on 2026-12-27

- Corrected outdated statements about CI, direct `PORT` access, OLED bus data,
  the report figure and the automated tests.
- Brought English and Portuguese to the same level of detail and added Spanish.
- Extended the validator: it compares the structure of every section across
  languages, checks the root READMEs, checks that the workflow is described as
  manual, and runs the test inventory check, which existed but was never called.
- Named the display pipeline stages in `sketch.ino`. The compiled firmware was
  byte-identical before and after.
- Published revision 2 of the technical report.
- Made the root `README.md` English, with `README.pt-BR.md` and `README.es.md`,
  and added a section on what can be reused. The reuse example and the
  standalone modules compile.
- Replaced the CC0 summary with the full legal text; GitHub now detects
  `CC0-1.0`. Added `CITATION.cff`.
- Added `.gitattributes` rules so that GitHub reports C++ as the main language.

- Split the TFT and OLED drawing into units of a few milliseconds.
- Added the hardware watchdog (`watchdog.h`) and the stack high-water mark
  (`stack_monitor.h`). The original baseline is commit `306c274`.

## Simulation results

Measured on 2026-12-27 with `simavr` (ATmega328P, a TFT model that decodes the
software SPI signals, and an OLED that only acknowledges). Wokwi and a real board
may differ. "Before" is commit `cb6dec4`.

| Measurement | Before | After splitting the drawing |
| --- | --- | --- |
| Longest callback | 284 ms | 7 ms |
| Largest lateness | 278 ms | 8 ms |
| Missed releases in one minute | about 8000 | about 60 |
| `APP BUSY` | 76% | 24% |
| Button press to green LED, mean / maximum | 68 / 139 ms | 34 / 43 ms (30 ms is debounce) |
| `SRAM FREE` / `RAM LOW` | 1228 / 1020 bytes | 1132 / 960 bytes |
| Time until the initial screen is drawn | 4.7 s | 4.1 s |

The watchdog recovered from a forced hang with and without interrupts, also with
the Uno bootloader in place, and never restarted the board during normal runs.

Splitting the drawing also fixed the event console, which used to stop after the
first lines because the metrics took every display release.

To repeat these measurements, see [`tools/simulation/`](../tools/simulation/README.md).

The drawing budget (`step_budget_us`) is 3000 µs. With 1000 or 2000 µs the button
answered at almost the same speed but the screen was updated less often; with
5000 µs more releases were missed.

## Verified on GitHub

The `Repository validation` workflow passed on 2026-12-27 for commit `bc67238`,
including the compilation with the pinned Arduino CLI, core and libraries (22760
bytes of flash, 70%; 889 bytes of static SRAM, 43%):
[run 52121498804](https://github.com/Argus-Kepheus/arduino-uno-cooperative/actions/runs/52121498804).

## Not verified

- The current firmware was not run on Wokwi or on a real board.
- The Spanish text was not reviewed by a person.
- It is not known whether the maintainer ever ran the project on a real board.

## Decisions

| Topic | Decision |
| --- | --- |
| Canonical language | English; Portuguese and Spanish are maintained translations |
| Hindi | No translation; developers in India commonly read technical English |
| Simplified Chinese | Not now. Reconsider if readers from China show interest, only for the root README, and only with a reviewer who reads Chinese |
| Technical report | Portuguese only; a dated snapshot, changed only through a new revision |
| CI | Manual only (`workflow_dispatch`); do not add automatic triggers |
| Dispatching CI | Only when the maintainer asks for it |
| Hardware SPI | Not now: it needs D12, and every Uno pin is in use |
| Watchdog | Plain reset mode, because the interrupt mode does not recover a hang with interrupts disabled |
| License | CC0 1.0, unchanged |

## Remaining future work, assessed on 2026-12-27

| Item | Assessment |
| --- | --- |
| Per-task jitter | Feasible; costs some SRAM |
| Interval saved in EEPROM | Simple, with little benefit |
| Priorities | Little benefit: a slow task would still delay the others |
| Hardware SPI | Would speed up the TFT, but needs a free pin |
| Comparison with `TaskScheduler` and AceRoutine | A separate study |
| Serial status line | A likely source of the remaining 7 ms callback, because the line is longer than the serial buffer. Not measured separately |

## Related repositories

Reviewed on 2026-12-27 without changes. The maintainer postponed work on them.

- `esp32-asyncio`: documentation in English, Portuguese and Spanish; the root
  README is in English.
- `2d-plotter`: the least aligned of the three. The technical specification has 14
  sections in Portuguese and 10 in English, and there is no language validation.
  The same approach used here can be applied.

## Working on this repository

- Follow [`AGENTS.md`](../AGENTS.md): work directly on `main`.
- Pull `main` first; the changes above were made outside the local clone.
- Edit facts in `config/`, then regenerate. Never edit generated files or
  regions by hand.
- When a document changes, change all three languages and advance
  `content_revision` in the files and in `docs/metadata.json`.
- Before committing, run:

```text
python tools/generate_project_config.py --check
python tools/generate_avr_contracts.py --check
python tools/generate_libraries.py --check
python tools/generate_docs.py --check
python -m unittest discover -s tests -p "test_*.py" -v
python tools/validate_repository.py
```

## Next session: Monday, 2026-12-28

In this order, on a computer:

1. Fill in the description, website and topics on GitHub, and push the baseline
   tag: [github-presence.md](github-presence.md), steps 1 to 3.
2. Update the Wokwi project with the current files and run the
   [integrated acceptance](integrated-acceptance.md).
3. Take a new screenshot on Wokwi and replace `report/figures/front-cover.png`.
   The current one shows the old screen, with overlapping text and an event list
   that stopped. The READMEs use the same file; the report PDF keeps its own copy
   until a new revision.
4. Approve and publish [release 1.0](release-1.0-notes.md).
5. Create the forum account, review the text and publish the
   [forum post](forum-post.md).

At any time: the [Spanish review](spanish-review.md).

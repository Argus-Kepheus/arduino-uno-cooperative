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

## Not verified

- Nothing was run on Wokwi, on a real board or in GitHub Actions.
- `tools/build_firmware.py` was not run to the end, because that session could not
  reach the Arduino package server. The same sketch was compiled with Arduino CLI
  1.5.1, the pinned core and the pinned libraries, but with the `avr-gcc` 7.3.0 of
  the Linux distribution: 22760 bytes of flash (70%), 889 bytes of static SRAM
  (43%), no warnings in the project files.
- The Spanish text was not reviewed by a person.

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

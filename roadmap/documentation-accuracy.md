# Correct outdated statements in the documentation

Added: 2026-12-27.

| Where | Statement | Fact |
| --- | --- | --- |
| `docs/EN` and `docs/PT` `architecture.md`, `tools/README.md` | CI runs on pushes and pull requests | The workflow is manual only (`workflow_dispatch`) |
| `docs/EN` and `docs/PT` `technical-specification.md` | Direct `PORT` access is future work | `avr_fast_io.h` already implements it |
| `docs/EN` and `docs/PT` `pinout.md` | OLED bus frequency and supply are summarized in `displays.md` | The generated table there omits both |
| `report/README.md` | `figures/` awaits a future Wokwi capture | `front-cover.png` is already there |
| `tools/README.md` | `tests/` is reserved for future automated tests | The suite exists and runs |

Why: readers and agents act on these statements, and the validator does not
check prose.

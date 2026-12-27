# Run the integrated acceptance

Added: 2026-12-27. Who acts: the maintainer, or a local agent at the
maintainer's request.

1. Build with the pinned Arduino CLI: `python tools/build_firmware.py`.
2. Compare the [Wokwi project](https://wokwi.com/projects/472743544463123457)
   with this repository and update it if it differs. Wokwi keeps its own copy,
   and `sketch.ino` changed on 2026-12-27 (names only, same behavior).
3. Run the simulation and complete the
   [validation checklist](../docs/EN/validation-checklist.md), including the
   result record.
4. If the maintainer asks for it, start the `Repository validation` workflow by
   hand on GitHub and check the result.
5. If a real board is available, repeat the checklist on it and record free
   SRAM, longest callback, lateness and missed releases.

Why: the automatic checks do not prove behavior on Wokwi or on a real board, and
a release should point to a version that was run.

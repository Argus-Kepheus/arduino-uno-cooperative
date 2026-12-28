# Run the integrated acceptance

Added: 2026-12-27. Who acts: the maintainer, or a local agent at the
maintainer's request.

1. Compare the [Wokwi project](https://wokwi.com/projects/472743544463123457)
   with this repository and update it if it differs. Wokwi keeps its own copy.
   Compared on 2026-12-28: its firmware is still the initial commit `85d6bd4`,
   without `avr_contracts.h`, `avr_fast_io.h`, `stack_monitor.h` and
   `watchdog.h`. Its `diagram.json` had a better TFT layout, which was copied to
   this repository. The project needs `sketch.ino`,
   `diagram.json`, `libraries.txt` and every `.h` file in the root of this
   repository. To put them in one file:

   ```text
   git archive --format=zip -o build/wokwi.zip HEAD sketch.ino diagram.json libraries.txt $(git ls-files '*.h')
   ```

2. Run the simulation and complete the
   [validation checklist](../docs/EN/validation-checklist.md), including the
   result record.
3. Force a hang once, with a temporary `for (;;) {}` in a callback, and confirm
   that the board restarts. Do not commit that change.
4. If a real board is available, repeat the checklist on it and record free
   SRAM, longest callback, lateness and missed releases.

The build with the pinned Arduino CLI and the GitHub workflow already passed; see
[context.md](context.md). Repeat them if the firmware changes.

Why: the automatic checks do not prove behavior on Wokwi or on a real board, and
a release should point to a version that was run.

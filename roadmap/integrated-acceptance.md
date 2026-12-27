# Run the integrated acceptance

Added: 2026-12-27. Who acts: the maintainer, or a local agent at the
maintainer's request.

1. Compare the [Wokwi project](https://wokwi.com/projects/472743544463123457)
   with this repository and update it if it differs. Wokwi keeps its own copy,
   and on 2026-12-27 `sketch.ino`, `metrics.h`,
   `project_config.h`, `tft_dashboard.h` and `oled_status.h` changed and
   `watchdog.h` and `stack_monitor.h` were added. The project needs `sketch.ino`,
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

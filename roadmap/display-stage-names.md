# Name the display pipeline stages

Added: 2026-12-27.

Replace the numbers 0 to 5 and the limit 6 in `serviceDisplays()`
(`sketch.ino`) with named constants. The firmware behavior must not change.

Why: the number of stages is written separately from the stages themselves, so
adding one requires changing two places.

# Complete the GitHub page and publish a release

Added: 2026-12-27. Who acts: the maintainer, or a local agent signed in to
GitHub as the maintainer. The maintainer approved the header values on
2026-12-27; they could not be applied because that session had no access to
repository settings.

## 1. Header (approved)

With an authenticated GitHub CLI:

```text
gh repo edit Argus-Kepheus/arduino-uno-cooperative \
  --description "Cooperative multitasking on Arduino Uno (ATmega328P) without an RTOS: a static, non-blocking C++ scheduler running 11 tasks, with SSD1306 OLED, ILI9341 TFT and live timing/SRAM metrics. Wokwi simulation included." \
  --homepage "https://wokwi.com/projects/472743544463123457" \
  --add-topic arduino,arduino-uno,atmega328p,avr,cpp,embedded,firmware,multitasking,cooperative-multitasking,scheduler,non-blocking,ssd1306,ili9341,wokwi
```

Or on the repository page: the gear next to **About**, then Description, Website
and Topics.

## 2. Main language

Check that GitHub shows C++ instead of Python. The rules are in
`.gitattributes`, but GitHub had not recalculated the statistics when this was
written. If it still shows Python, review those rules.

## 3. Baseline tag

The maintainer approved a tag for the original baseline, but that session could
not push tags:

```text
git tag -a baseline-2026-12-27 306c274 -m "Baseline before the watchdog and stack high-water mark"
git push origin baseline-2026-12-27
```

## 4. Release 1.0

Proposed, not yet approved. The [draft notes](release-1.0-notes.md) are ready:
confirm the version and the text with the maintainer before publishing. Do it after the
[integrated acceptance](integrated-acceptance.md), so that people can download a
stable version that was run.

Why: the description and topics are what GitHub search uses most, and all three
header fields were empty.

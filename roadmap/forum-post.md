# Publish the project on the Arduino Forum

Added: 2026-12-27. Who acts: the maintainer, who creates the account, reviews
the text and publishes it. An agent must not publish it without the maintainer's
approval of the final text.

- Category: [Showcase](https://forum.arduino.cc/c/projects/showcase/45).
- The [forum rules](https://forum.arduino.cc/faq) ask people not to sign posts
  and not to post the same thing in several topics.
- Before publishing, ask the maintainer whether the project was ever run on a
  real board. The text assumes that it was not.
- Attach `report/figures/front-cover.png`.
- Publish after the [GitHub page](github-presence.md) is complete, because the
  post sends people there.

## Title

11 cooperative tasks on an Uno, no RTOS and no delay(): free code and Wokwi simulation

## Text

Hi everyone,

I wanted to see how far cooperative multitasking could go on a plain Uno R3 with
2 KiB of SRAM, so I wrote a small static scheduler in C++ and built a demo around
it. I'm sharing it so that anyone with the same question can start from working
code.

The demo runs 11 tasks at different rates:

- six independent blinking LEDs, with an interval you can change while they run
- three push buttons with non-blocking debounce
- an ILI9341 TFT dashboard and an SSD1306 OLED, updated in small steps
- live metrics: free SRAM, longest callback, lateness and missed releases

You can run it in the browser, with no hardware:
<https://wokwi.com/projects/472743544463123457>

Code and documentation (English, Portuguese and Spanish):
<https://github.com/Argus-Kepheus/arduino-uno-cooperative>

If you only need one part, the README lists which files to copy for the
scheduler, the debounce or the metrics. Everything is CC0 (public domain), so you
can use it in any project.

The main limitation is that nothing is preempted, so a slow task delays all the
others. The hardest part was the TFT, which uses software SPI: drawing whole lines
held everything up for almost 300 ms. Drawing one character at a time within a
3 ms budget brought the longest task down to about 7 ms in simulation.

I developed it around the Wokwi simulation, so I'd especially like to hear from
anyone who builds it on a real board. What lateness and free SRAM do you get?
Suggestions about the scheduler are welcome too.

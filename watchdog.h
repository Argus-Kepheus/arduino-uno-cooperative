#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <Arduino.h>

#if defined(__AVR__)
#include <avr/wdt.h>
#endif

#include "project_config.h"


/*
 * Hardware watchdog.
 *
 * The board restarts if loop() stops completing scheduler passes for
 * Config::WATCHDOG_TIMEOUT_MS. It is fed in one place only, after each pass,
 * so a callback that never returns cannot keep it alive.
 *
 * begin() must be the last step of setup(): drawing the initial TFT screen
 * takes several seconds, longer than the timeout.
 *
 * Include this header from a single translation unit: it defines startup code.
 */
namespace Watchdog {


#if defined(__AVR__)

extern "C" {

// Not cleared at startup, so the value stored in .init3 survives.
uint8_t watchdogResetFlags __attribute__((section(".noinit"), used));


/*
 * After a watchdog reset the watchdog stays enabled with its shortest timeout.
 * It must be turned off before setup(), or the board would restart forever.
 */
void watchdogStopAtStartup() __attribute__((naked, used, section(".init3")));

void watchdogStopAtStartup() {

  __asm__ __volatile__(
      "    in r24, %0\n"
      "    sts watchdogResetFlags, r24\n"
      "    out %0, __zero_reg__\n"
      "    wdr\n"
      "    lds r24, %1\n"
      "    ori r24, %2\n"
      "    sts %1, r24\n"
      "    sts %1, __zero_reg__\n"
      :
      : "I"(_SFR_IO_ADDR(MCUSR)),
        "n"(_SFR_MEM_ADDR(WDTCSR)),
        "M"(_BV(WDCE) | _BV(WDE)));
}

}  // extern "C"

#endif


/*
 * True when the last reset was caused by the watchdog. Best effort: the Uno
 * bootloader in the Arduino core clears the flag before the firmware starts.
 */
inline bool causedLastReset() {

#if defined(__AVR__)

  return
      (watchdogResetFlags & _BV(WDRF)) !=
      0;

#else

  return false;

#endif
}


inline void begin() {

#if defined(__AVR__)

  if (Config::WATCHDOG_ENABLED) {

    wdt_enable(
        Config::WATCHDOG_TIMEOUT_CODE);
  }

#endif
}


inline void feed() {

#if defined(__AVR__)

  wdt_reset();

#endif
}


}  // namespace Watchdog


#endif

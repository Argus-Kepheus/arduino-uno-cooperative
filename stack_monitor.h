#ifndef STACK_MONITOR_H
#define STACK_MONITOR_H

#include <Arduino.h>


/*
 * Stack high-water mark.
 *
 * Before main() runs, the free SRAM between the static data and the top of
 * the stack is filled with a known pattern. The stack overwrites the pattern
 * as it grows, so the bytes that still hold it have never been used. Counting
 * them gives the smallest amount of free SRAM since startup, including the
 * depth reached inside library calls and interrupts, which a periodic sample
 * cannot see.
 *
 * Include this header from a single translation unit: it defines the startup
 * code that writes the pattern.
 */
namespace StackMonitor {


// An enumerator, so that the startup assembly receives a literal.
enum : uint8_t { FILL_PATTERN = 0xC5 };


#if defined(__AVR__)

extern "C" {

extern uint8_t __heap_start;
extern char *__brkval;


/*
 * .init3 runs after the stack pointer is set and before static data is
 * initialized. The function has no prologue and no return: execution falls
 * through to the next startup section, so it must stay in assembly.
 */
void stackMonitorFill() __attribute__((naked, used, section(".init3")));

void stackMonitorFill() {

  __asm__ __volatile__(
      "    ldi r30, lo8(__heap_start)\n"
      "    ldi r31, hi8(__heap_start)\n"
      "    ldi r24, %0\n"
      "    ldi r25, hi8(%1)\n"
      "    rjmp 2f\n"
      "1:  st Z+, r24\n"
      "2:  cpi r30, lo8(%1)\n"
      "    cpc r31, r25\n"
      "    brlo 1b\n"
      "    breq 1b\n"
      :
      : "n"((int)FILL_PATTERN),
        "i"(RAMEND));
}

}  // extern "C"

#endif


/*
 * Smallest free SRAM observed since startup, in bytes.
 *
 * A stack frame can contain bytes that were reserved but never written, so
 * the count stops at the first byte that lost the pattern.
 */
inline int16_t minimumFreeBytes() {

#if defined(__AVR__)

  const uint8_t *cursor =
      (__brkval == 0)
          ? &__heap_start
          : (const uint8_t *)__brkval;


  const uint8_t *const first =
      cursor;


  while (
      cursor <= (const uint8_t *)RAMEND &&
      *cursor == FILL_PATTERN) {

    ++cursor;
  }


  return
      (int16_t)(
          cursor -
          first);

#else

  return -1;

#endif
}


}  // namespace StackMonitor


#endif

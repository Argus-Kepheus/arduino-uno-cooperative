/*
 * Runs the compiled firmware on a simulated ATmega328P (simavr), prints the
 * serial output with timestamps, presses the main button, measures how long the
 * green LED takes to answer, and saves what the TFT shows.
 *
 * Models:
 *   TFT   decodes the ILI9341 commands sent through software SPI.
 *   OLED  only acknowledges I2C transfers; its content is not decoded.
 *
 * See README.md in this folder.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <simavr/avr_ioport.h>
#include <simavr/avr_twi.h>
#include <simavr/avr_uart.h>
#include <simavr/sim_avr.h>
#include <simavr/sim_elf.h>
#include <simavr/sim_hex.h>

#define CLOCK_HZ 16000000UL
#define TFT_WIDTH 320
#define TFT_HEIGHT 240
#define OLED_ADDRESS 0x3C
#define BOOTLOADER_START 0x7E00

/* Port B bits, as assigned in config/hardware.json. */
enum { GREEN_LED = 0, TFT_DC = 1, TFT_CS = 2, TFT_MOSI = 3, TFT_SCK = 5 };

static avr_t *avr;

static double now(void) { return (double)avr->cycle / CLOCK_HZ; }

/* Serial output ----------------------------------------------------------- */

static void on_serial(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)param;
  if (value == '\n') printf("  [t=%.2fs]\n", now());
  else if (value != '\r') putchar((int)value);
}

/* OLED: acknowledge everything sent to its address ------------------------- */

static avr_irq_t *twi;
static int oled_selected;

static void acknowledge(uint8_t address) {
  avr_raise_irq(twi + TWI_IRQ_INPUT,
                avr_twi_irq_msg(TWI_COND_ACK, address, 1));
}

static void on_twi(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)param;
  avr_twi_msg_irq_t message;
  message.u.v = value;
  if (message.u.twi.msg & TWI_COND_STOP) oled_selected = 0;
  if (message.u.twi.msg & TWI_COND_START) {
    oled_selected = (message.u.twi.addr >> 1) == OLED_ADDRESS;
    if (oled_selected) acknowledge(message.u.twi.addr);
  }
  if (oled_selected && (message.u.twi.msg & TWI_COND_WRITE))
    acknowledge(message.u.twi.addr);
}

/* TFT --------------------------------------------------------------------- */

static uint16_t screen[TFT_HEIGHT][TFT_WIDTH];
static int data_mode, chip_select = 1, mosi, bit_count, shift;
static int command, parameter_count;
static uint8_t parameters[4];
static int x0, x1, y0, y1, x, y;

static void tft_byte(uint8_t value) {
  if (!data_mode) {
    command = value;
    parameter_count = 0;
    if (command == 0x2C) { x = x0; y = y0; }  /* RAMWR */
    return;
  }

  if (command == 0x2C) {
    parameters[parameter_count++ & 1] = value;
    if (parameter_count & 1) return;
    if (x < TFT_WIDTH && y < TFT_HEIGHT)
      screen[y][x] = (uint16_t)(parameters[0] << 8 | parameters[1]);
    if (++x > x1) { x = x0; if (++y > y1) y = y0; }
    return;
  }

  if ((command == 0x2A || command == 0x2B) && parameter_count < 4) {
    parameters[parameter_count++] = value;
    if (parameter_count == 4) {
      const int first = parameters[0] << 8 | parameters[1];
      const int last = parameters[2] << 8 | parameters[3];
      if (command == 0x2A) { x0 = first; x1 = last; }  /* CASET */
      else { y0 = first; y1 = last; }                  /* PASET */
    }
  }
}

static void on_dc(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)param; data_mode = (int)value;
}
static void on_mosi(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)param; mosi = (int)value;
}
static void on_cs(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)param; chip_select = (int)value; bit_count = 0;
}
static void on_sck(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)param;
  if (!value || chip_select) return;
  shift = (shift << 1 | mosi) & 0xFF;
  if (++bit_count == 8) { bit_count = 0; tft_byte((uint8_t)shift); }
}

static int save_screen(const char *path) {
  FILE *file = fopen(path, "wb");
  if (!file) { perror(path); return 1; }
  fprintf(file, "P6\n%d %d\n255\n", TFT_WIDTH, TFT_HEIGHT);
  for (int row = 0; row < TFT_HEIGHT; ++row)
    for (int column = 0; column < TFT_WIDTH; ++column) {
      const uint16_t pixel = screen[row][column];
      fputc((pixel >> 11) * 255 / 31, file);
      fputc((pixel >> 5 & 63) * 255 / 63, file);
      fputc((pixel & 31) * 255 / 31, file);
    }
  return fclose(file);
}

/* Main button and green LED ------------------------------------------------ */

static double pressed_at = -1, delay_sum, delay_max;
static int changes_sent, changes_answered;

/* The level is set as an external pull, so that firmware writes to other pins
   of port C do not release the button. All buttons are active low. */
static void set_main_button(int level) {
  avr_ioport_external_t external = {
      .name = 'C', .mask = 7, .value = (unsigned)(level ? 7 : 6)};
  avr_ioctl(avr, AVR_IOCTL_IOPORT_SET_EXTERNAL('C'), &external);
  for (int pin = 0; pin < 3; ++pin)
    avr_raise_irq(avr_io_getirq(avr, AVR_IOCTL_IOPORT_GETIRQ('C'), pin),
                  pin == 0 ? (uint32_t)level : 1);
}

static void on_green_led(struct avr_irq_t *irq, uint32_t value, void *param) {
  (void)irq; (void)value; (void)param;
  if (pressed_at < 0) return;
  const double delay = (now() - pressed_at) * 1000;
  delay_sum += delay;
  if (delay > delay_max) delay_max = delay;
  ++changes_answered;
  pressed_at = -1;
}

/* Setup -------------------------------------------------------------------- */

static void load_bootloader(const char *path) {
  ihex_chunk_p chunks = NULL;
  const int count = read_ihex_chunks(path, &chunks);
  if (count <= 0) { fprintf(stderr, "Cannot read %s\n", path); exit(1); }
  for (int i = 0; i < count; ++i)
    if (chunks[i].baseaddr + chunks[i].size <= avr->flashend + 1)
      memcpy(avr->flash + chunks[i].baseaddr, chunks[i].data, chunks[i].size);
  avr->reset_pc = avr->pc = BOOTLOADER_START;
  avr->codeend = avr->flashend;
}

static void watch(char port, int pin, avr_irq_notify_t callback) {
  avr_irq_register_notify(
      avr_io_getirq(avr, AVR_IOCTL_IOPORT_GETIRQ(port), pin), callback, NULL);
}

static void usage(void) {
  fprintf(stderr,
          "Usage: uno_simulator FIRMWARE.elf [--seconds N] [--press]\n"
          "       [--no-oled] [--bootloader FILE.hex] [--screen FILE.ppm]\n");
  exit(2);
}

int main(int argc, char **argv) {
  const char *firmware_path = NULL, *bootloader = NULL, *screen_path = NULL;
  double seconds = 30;
  int press = 0, oled = 1;

  for (int i = 1; i < argc; ++i) {
    if (!strcmp(argv[i], "--press")) press = 1;
    else if (!strcmp(argv[i], "--no-oled")) oled = 0;
    else if (!strcmp(argv[i], "--seconds") && i + 1 < argc) seconds = atof(argv[++i]);
    else if (!strcmp(argv[i], "--bootloader") && i + 1 < argc) bootloader = argv[++i];
    else if (!strcmp(argv[i], "--screen") && i + 1 < argc) screen_path = argv[++i];
    else if (argv[i][0] != '-' && !firmware_path) firmware_path = argv[i];
    else usage();
  }
  if (!firmware_path) usage();

  elf_firmware_t firmware;
  memset(&firmware, 0, sizeof(firmware));
  if (elf_read_firmware(firmware_path, &firmware)) return 1;

  avr = avr_make_mcu_by_name("atmega328p");
  if (!avr) return 1;
  avr_init(avr);
  firmware.frequency = CLOCK_HZ;
  avr_load_firmware(avr, &firmware);
  avr->frequency = CLOCK_HZ;
  if (bootloader) load_bootloader(bootloader);

  uint32_t flags = 0;
  avr_ioctl(avr, AVR_IOCTL_UART_GET_FLAGS('0'), &flags);
  flags &= ~(uint32_t)AVR_UART_FLAG_STDIO;
  avr_ioctl(avr, AVR_IOCTL_UART_SET_FLAGS('0'), &flags);
  avr_irq_register_notify(
      avr_io_getirq(avr, AVR_IOCTL_UART_GETIRQ('0'), UART_IRQ_OUTPUT),
      on_serial, NULL);

  twi = avr_io_getirq(avr, AVR_IOCTL_TWI_GETIRQ(0), 0);
  if (oled) avr_irq_register_notify(twi + TWI_IRQ_OUTPUT, on_twi, NULL);

  watch('B', TFT_DC, on_dc);
  watch('B', TFT_CS, on_cs);
  watch('B', TFT_MOSI, on_mosi);
  watch('B', TFT_SCK, on_sck);
  watch('B', GREEN_LED, on_green_led);
  set_main_button(1);

  int level = 1;
  double next_change = 8;
  srand(1);

  while (now() < seconds) {
    const int state = avr_run(avr);
    if (state == cpu_Done || state == cpu_Crashed) {
      printf("The simulated CPU stopped at %.3f s\n", now());
      return 1;
    }
    if (press && now() > next_change) {
      level = !level;
      set_main_button(level);
      pressed_at = now();
      ++changes_sent;
      next_change += 0.4 + (rand() % 1000) / 2500.0;
    }
  }

  printf("Simulated time: %.1f s\n", now());
  if (press)
    printf("Button changes: %d sent, %d answered; mean %.1f ms, maximum %.1f ms\n",
           changes_sent, changes_answered,
           changes_answered ? delay_sum / changes_answered : 0, delay_max);
  return screen_path ? save_screen(screen_path) : 0;
}

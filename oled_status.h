#ifndef OLED_STATUS_H
#define OLED_STATUS_H

#include <Arduino.h>
#include <Wire.h>

#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>

#include "display_activity.h"
#include "metrics.h"
#include "project_config.h"


class OledStatus {

 public:

  OledStatus()
      :
        available_(false),

        lastRefreshMs_(0) {
  }


  // ---------------------------------------------------------------------------
  // Initialization
  // ---------------------------------------------------------------------------

  bool begin() {

    Wire.begin();


    Wire.setClock(
        Config::OLED_I2C_CLOCK_HZ);


    /*
     * Probe the configured OLED address before initializing the controller.
     */

    Wire.beginTransmission(
        Config::OLED_I2C_ADDRESS);


    if (
        Wire.endTransmission() !=
        0) {


      available_ =
          false;


      return false;
    }


    DisplayActivity::busyBegin();


    oled_.begin(
        &Adafruit128x64,
        Config::OLED_I2C_ADDRESS);


    oled_.setFont(
        System5x7);


    oled_.clear();


    DisplayActivity::busyEnd();


    available_ =
        true;


    lastRefreshMs_ =
        0;


    return true;
  }


  bool available() const {

    return available_;
  }


  // ---------------------------------------------------------------------------
  // Rate-limited refresh
  // ---------------------------------------------------------------------------

  // True, once per refresh period, when a new panel should be drawn.
  bool refreshDue(
      uint32_t nowMs) {

    if (
        !available_ ||
        (
            lastRefreshMs_ != 0 &&
            (uint32_t)(nowMs - lastRefreshMs_) <
                Config::OLED_REFRESH_PERIOD_MS)) {

      return false;
    }


    lastRefreshMs_ =
        nowMs;


    return true;
  }


  // Draw one of the ROW_COUNT panel rows.
  static const uint8_t ROW_COUNT =
      8;


  void drawRow(
      uint8_t row,
      const MetricsSnapshot &metrics,
      uint16_t blinkIntervalMs) {

    char line[24];


    switch (row) {

      case 0:
        strcpy_P(line, PSTR("UNO COOPERATIVE"));
        break;

      case 1:
        snprintf_P(line, sizeof(line), PSTR("INT %4u ms"), blinkIntervalMs);
        break;

      case 2:
        snprintf_P(line, sizeof(line), PSTR("BUSY %3u %%"), metrics.appBusyPercent);
        break;

      case 3:
        snprintf_P(line, sizeof(line), PSTR("RAM %5d B"), metrics.freeRamBytes);
        break;

      case 4:
        snprintf_P(line, sizeof(line), PSTR("LOW %5d B"), metrics.minFreeRamBytes);
        break;

      case 5:
        snprintf_P(
            line, sizeof(line), PSTR("PASS %7lu"),
            (unsigned long)metrics.passesPerSecond);
        break;

      case 6:
        snprintf_P(
            line, sizeof(line), PSTR("LATE %5lu ms"),
            (unsigned long)metrics.maxLateMs);
        break;

      case 7:
        snprintf_P(
            line, sizeof(line), PSTR("OVR %8lu"),
            (unsigned long)metrics.overruns);
        break;

      default:
        return;
    }


    DisplayActivity::busyBegin();

    printLine(
        row,
        line);

    DisplayActivity::busyEnd();
  }


 private:

  // ---------------------------------------------------------------------------
  // Fixed-width OLED row
  // ---------------------------------------------------------------------------

  void printLine(
      uint8_t row,
      const char *text) {


    /*
     * Sixteen columns are sufficient for the diagnostic fields and reduce
     * I2C traffic compared with rewriting the full 21-character width.
     */

    char padded[17];


    uint8_t i =
        0;


    while (
        i < 16 &&
        text[i] != '\0') {


      padded[i] =
          text[i];


      ++i;
    }


    while (i < 16) {

      padded[i++] =
          ' ';
    }


    padded[16] =
        '\0';


    oled_.setCursor(
        0,
        row);


    oled_.print(
        padded);
  }


  SSD1306AsciiWire oled_;

  bool available_;

  uint32_t lastRefreshMs_;
};


#endif
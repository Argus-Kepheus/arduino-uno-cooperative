#ifndef TFT_DASHBOARD_H
#define TFT_DASHBOARD_H

#include <Arduino.h>

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "display_activity.h"
#include "metrics.h"
#include "project_config.h"


class TftDashboard {

 public:

  enum EventCode : uint8_t {

    EVENT_STARTUP = 0,

    EVENT_BUTTON_PRESSED,

    EVENT_BUTTON_RELEASED,

    EVENT_INTERVAL_CHANGED,

    EVENT_OLED_OK,

    EVENT_OLED_FAIL
  };


  /*
   * Numeric fields, in drawing order.
   */
  enum Field : uint8_t {
    FIELD_INTERVAL = 0,
    FIELD_BUTTON,
    FIELD_BUSY,
    FIELD_FREE_RAM,
    FIELD_PASSES,
    FIELD_MAX_CALLBACK,
    FIELD_MAX_LATE,
    FIELD_OVERRUNS,
    FIELD_MIN_FREE_RAM,
    FIELD_COUNT
  };


  TftDashboard()
      :
        /*
         * Four mandatory arguments select Adafruit software SPI:
         *
         * CS, DC, MOSI, SCK
         */
        tft_(
            Config::TFT_CS_PIN,
            Config::TFT_DC_PIN,
            Config::TFT_MOSI_PIN,
            Config::TFT_SCK_PIN),

        busyGraphX_(0),

        ramGraphX_(0),

        consoleRow_(0),

        eventHead_(0),

        eventTail_(0),

        eventCount_(0),

        textX_(0),
        textY_(0),
        textColor_(0),
        textCells_(0),
        textIndex_(0),

        validFields_(0) {
  }


  // ---------------------------------------------------------------------------
  // Initialization
  // ---------------------------------------------------------------------------

  void begin() {

    /*
     * The software-SPI/display-activity pin relationship is protected by the
     * generated AVR contracts.
     */

    DisplayActivity::begin();


    DisplayActivity::busyBegin();


    tft_.begin();


    tft_.setRotation(
        Config::TFT_ROTATION);


    tft_.fillScreen(
        ILI9341_BLACK);


    drawStaticLayout();


    DisplayActivity::busyEnd();
  }


  // ---------------------------------------------------------------------------
  // Event queue
  // ---------------------------------------------------------------------------

  void log(
      EventCode code,
      int16_t value = 0) {


    /*
     * Serial remains the authoritative diagnostic channel.
     */

    printEventToSerial(
        code,
        value);


    /*
     * Fixed-size circular queue.
     *
     * No String, malloc, new or dynamic container.
     */

    if (
        eventCount_ ==
        EVENT_QUEUE_SIZE) {


      eventTail_ =
          (
              eventTail_ +
              1
          )
          %
          EVENT_QUEUE_SIZE;


      --eventCount_;
    }


    events_[eventHead_].code =
        code;


    events_[eventHead_].value =
        value;


    eventHead_ =
        (
            eventHead_ +
            1
        )
        %
        EVENT_QUEUE_SIZE;


    ++eventCount_;
  }


  // ---------------------------------------------------------------------------
  // Incremental drawing
  // ---------------------------------------------------------------------------

  /*
   * Every public drawing function below performs one short unit of work: one
   * graph column or one character. The caller decides how many units fit in a
   * scheduler release, so no drawing operation holds up the other tasks.
   */


  // True while a line of text is only partly drawn.
  bool textPending() const {

    return
        textIndex_ <
        textCells_;
  }


  void drawNextCharacter() {

    if (!textPending()) {
      return;
    }


    DisplayActivity::busyBegin();


    drawCharacter(
        textX_,
        textY_,
        text_[textIndex_],
        textColor_);


    DisplayActivity::busyEnd();


    textX_ +=
        CELL_W;

    ++textIndex_;
  }


  void updateBusyGraph(
      uint8_t percent) {

    drawGraphColumn(
        BUSY_GRAPH_X + busyGraphX_,
        percent,
        ILI9341_RED);


    busyGraphX_ =
        (busyGraphX_ + 1) %
        GRAPH_W;
  }


  void updateRamGraph(
      int16_t freeRamBytes) {

    const int16_t bounded =
        constrain(
            freeRamBytes,
            0,
            (int16_t)Config::SRAM_TOTAL_BYTES);


    drawGraphColumn(
        RAM_GRAPH_X + ramGraphX_,
        (uint8_t)(
            (int32_t)bounded *
            100L /
            Config::SRAM_TOTAL_BYTES),
        ILI9341_MAGENTA);


    ramGraphX_ =
        (ramGraphX_ + 1) %
        GRAPH_W;
  }


  /*
   * Prepare one numeric field. Returns false, without drawing, when the value
   * on the screen is already current. Otherwise the caller must finish it with
   * drawNextCharacter() before starting other text.
   */
  bool startField(
      Field field,
      const MetricsSnapshot &metrics,
      uint16_t blinkIntervalMs,
      bool mainButtonPressed) {

    int32_t value = 0;
    uint16_t color = ILI9341_WHITE;


    switch (field) {

      case FIELD_INTERVAL:
        value = blinkIntervalMs;
        color = ILI9341_CYAN;
        break;

      case FIELD_BUTTON:
        value = mainButtonPressed ? 1 : 0;
        color = mainButtonPressed ? ILI9341_GREEN : ILI9341_WHITE;
        break;

      case FIELD_BUSY:
        value = metrics.appBusyPercent;
        color = ILI9341_RED;
        break;

      case FIELD_FREE_RAM:
        value = metrics.freeRamBytes;
        color = ILI9341_MAGENTA;
        break;

      case FIELD_PASSES:
        value = metrics.passesPerSecond;
        color = ILI9341_YELLOW;
        break;

      case FIELD_MAX_CALLBACK:
        value = metrics.maxCallbackUs;
        color = ILI9341_ORANGE;
        break;

      case FIELD_MAX_LATE:
        value = metrics.maxLateMs;
        break;

      case FIELD_OVERRUNS:
        value = metrics.overruns;
        break;

      case FIELD_MIN_FREE_RAM:
        value = metrics.minFreeRamBytes;
        color =
            value >= (int32_t)Config::SRAM_MIN_FREE_BYTES
                ? ILI9341_GREEN
                : ILI9341_RED;
        break;

      default:
        return false;
    }


    const uint16_t mask =
        (uint16_t)(1U << field);


    if (
        (validFields_ & mask) &&
        cachedValues_[field] == value) {

      return false;
    }


    validFields_ |=
        mask;

    cachedValues_[field] =
        value;


    ltoa(
        value,
        text_,
        10);


    // Columns of the screen, in Field order. "RAM LOW:" is the widest label.
    static const uint16_t FIELD_X[FIELD_COUNT] PROGMEM = {
        32, 137, 249,
        32, 137, 254,
        32, 137, 260};


    const uint8_t row =
        field / 3;


    startText(
        pgm_read_word(&FIELD_X[field]),
        FIELDS_Y + row * FIELDS_ROW_H,
        color,
        FIELD_CELLS);


    return true;
  }


  /*
   * Prepare the oldest queued event. Returns false when the queue is empty.
   */
  bool startNextEvent() {

    if (eventCount_ == 0) {
      return false;
    }


    const Event event =
        events_[eventTail_];


    eventTail_ =
        (eventTail_ + 1) %
        EVENT_QUEUE_SIZE;

    --eventCount_;


    formatEvent(
        event.code,
        event.value,
        text_,
        sizeof(text_));


    startText(
        2,
        CONSOLE_Y + consoleRow_ * CELL_H,
        eventColor(event.code),
        EVENT_CELLS);


    consoleRow_ =
        (consoleRow_ + 1) %
        CONSOLE_ROWS;


    return true;
  }


 private:

  struct Event {

    EventCode code;

    int16_t value;
  };


  static const uint8_t EVENT_QUEUE_SIZE =
      6;


  static const int16_t GRAPH_Y =
      29;


  static const int16_t GRAPH_H =
      56;


  static const int16_t GRAPH_W =
      148;


  static const int16_t BUSY_GRAPH_X =
      4;


  static const int16_t RAM_GRAPH_X =
      168;


  static const int16_t CONSOLE_Y =
      150;


  static const uint8_t CONSOLE_ROWS =
      11;


  static const int16_t FIELDS_Y =
      99;

  static const int16_t FIELDS_ROW_H =
      14;


  // Classic Adafruit GFX font at size 1, including the blank column and row.
  static const uint8_t CELL_W =
      6;

  static const uint8_t CELL_H =
      8;


  // Every field and event line is padded with spaces to a fixed width, so the
  // new text also erases the old one.
  static const uint8_t FIELD_CELLS =
      9;

  static const uint8_t EVENT_CELLS =
      30;


  /*
   * Receives one character from Adafruit GFX and keeps its pixels in SRAM.
   *
   * Adafruit GFX sends the address of every pixel of an opaque character. On
   * software SPI that takes several milliseconds per character. Capturing the
   * glyph first allows the whole cell to be sent with a single address.
   */
  class GlyphCapture : public Adafruit_GFX {

   public:

    GlyphCapture()
        :
          Adafruit_GFX(CELL_W, CELL_H) {

      memset(
          rows,
          0,
          sizeof(rows));
    }


    void drawPixel(
        int16_t x,
        int16_t y,
        uint16_t color) override {

      if (
          color != 0 &&
          x >= 0 && x < CELL_W &&
          y >= 0 && y < CELL_H) {

        rows[y] |=
            (uint8_t)(1U << x);
      }
    }


    uint8_t rows[CELL_H];
  };


  // ---------------------------------------------------------------------------
  // Static screen
  // ---------------------------------------------------------------------------

  void drawStaticLayout() {

    tft_.drawRect(
        0,
        0,
        320,
        240,
        ILI9341_DARKGREY);


    drawLabel(6, 6, F("ARDUINO UNO COOPERATIVE"), ILI9341_WHITE);


    // Graphs ------------------------------------------------------------------

    drawLabel(BUSY_GRAPH_X, 19, F("APP BUSY"), ILI9341_RED);

    tft_.drawRect(
        BUSY_GRAPH_X - 1,
        GRAPH_Y,
        GRAPH_W + 2,
        GRAPH_H,
        ILI9341_DARKGREY);


    drawLabel(RAM_GRAPH_X, 19, F("SRAM FREE"), ILI9341_MAGENTA);

    tft_.drawRect(
        RAM_GRAPH_X - 1,
        GRAPH_Y,
        GRAPH_W + 2,
        GRAPH_H,
        ILI9341_DARKGREY);


    // Text rows ---------------------------------------------------------------

    const int16_t row1 = FIELDS_Y;
    const int16_t row2 = FIELDS_Y + FIELDS_ROW_H;
    const int16_t row3 = FIELDS_Y + 2 * FIELDS_ROW_H;

    drawLabel(4, row1, F("INT:"), ILI9341_WHITE);
    drawLabel(105, row1, F("BTN:"), ILI9341_WHITE);
    drawLabel(211, row1, F("BUSY:"), ILI9341_WHITE);

    drawLabel(4, row2, F("RAM:"), ILI9341_WHITE);
    drawLabel(105, row2, F("PASS:"), ILI9341_WHITE);
    drawLabel(211, row2, F("CBMAX:"), ILI9341_WHITE);

    drawLabel(4, row3, F("LATE:"), ILI9341_WHITE);
    drawLabel(105, row3, F("OVR:"), ILI9341_WHITE);
    drawLabel(211, row3, F("RAM LOW:"), ILI9341_WHITE);


    // Event console -----------------------------------------------------------

    tft_.drawFastHLine(
        0,
        140,
        320,
        ILI9341_DARKGREY);

    drawLabel(4, 141, F("EVENTS"), ILI9341_WHITE);
  }


  // ---------------------------------------------------------------------------
  // Text
  // ---------------------------------------------------------------------------

  // Schedule text_ for incremental drawing, padded with spaces to `cells`.
  void startText(
      int16_t x,
      int16_t y,
      uint16_t color,
      uint8_t cells) {

    uint8_t length =
        strlen(text_);


    while (length < cells) {
      text_[length++] = ' ';
    }


    textX_ = x;
    textY_ = y;
    textColor_ = color;
    textCells_ = cells;
    textIndex_ = 0;
  }


  // Draw a whole label at once. Used only during setup().
  void drawLabel(
      int16_t x,
      int16_t y,
      const __FlashStringHelper *label,
      uint16_t color) {

    PGM_P cursor =
        reinterpret_cast<PGM_P>(label);


    for (
        char c = pgm_read_byte(cursor);
        c != '\0';
        c = pgm_read_byte(++cursor)) {

      drawCharacter(
          x,
          y,
          c,
          color);

      x +=
          CELL_W;
    }
  }


  void drawCharacter(
      int16_t x,
      int16_t y,
      char c,
      uint16_t color) {

    GlyphCapture glyph;


    if (c != ' ') {

      glyph.drawChar(
          0,
          0,
          c,
          1,
          1,
          1);
    }


    tft_.startWrite();

    tft_.setAddrWindow(
        x,
        y,
        CELL_W,
        CELL_H);


    // Send runs of equal pixels; the controller advances by itself.
    bool runLit = false;
    uint8_t runLength = 0;

    for (uint8_t row = 0; row < CELL_H; ++row) {

      for (uint8_t column = 0; column < CELL_W; ++column) {

        const bool lit =
            (glyph.rows[row] >> column) & 1U;

        if (lit != runLit) {

          if (runLength > 0) {
            tft_.writeColor(
                runLit ? color : ILI9341_BLACK,
                runLength);
          }

          runLit = lit;
          runLength = 0;
        }

        ++runLength;
      }
    }

    tft_.writeColor(
        runLit ? color : ILI9341_BLACK,
        runLength);


    tft_.endWrite();
  }


  // ---------------------------------------------------------------------------
  // Graph column
  // ---------------------------------------------------------------------------

  void drawGraphColumn(
      int16_t x,
      uint8_t percent,
      uint16_t color) {

    const uint8_t height =
        GRAPH_H - 2;

    const uint8_t bar =
        (uint8_t)(
            (uint16_t)min(percent, (uint8_t)100) *
            height /
            100U);


    DisplayActivity::busyBegin();

    tft_.startWrite();

    tft_.setAddrWindow(
        x,
        GRAPH_Y + 1,
        1,
        height);


    if (bar < height) {
      tft_.writeColor(
          ILI9341_BLACK,
          height - bar);
    }

    if (bar > 0) {
      tft_.writeColor(
          color,
          bar);
    }


    tft_.endWrite();

    DisplayActivity::busyEnd();
  }


  // ---------------------------------------------------------------------------
  // Event formatting
  // ---------------------------------------------------------------------------

  uint16_t eventColor(
      EventCode code) const {


    switch (code) {

      case EVENT_BUTTON_PRESSED:

      case EVENT_BUTTON_RELEASED:

        return ILI9341_GREEN;


      case EVENT_INTERVAL_CHANGED:

        return ILI9341_BLUE;


      case EVENT_OLED_OK:

        return ILI9341_CYAN;


      case EVENT_OLED_FAIL:

        return ILI9341_RED;


      case EVENT_STARTUP:

      default:

        return ILI9341_WHITE;
    }
  }


  void formatEvent(
      EventCode code,
      int16_t value,
      char *buffer,
      size_t size) const {


    switch (code) {

      case EVENT_BUTTON_PRESSED:

        strncpy_P(
            buffer,
            PSTR("Button pressed -> green ON"),
            size);

        break;


      case EVENT_BUTTON_RELEASED:

        strncpy_P(
            buffer,
            PSTR("Button released -> green OFF"),
            size);

        break;


      case EVENT_INTERVAL_CHANGED:

        snprintf_P(
            buffer,
            size,
            PSTR("Blue LEDs interval -> %d ms"),
            value);

        break;


      case EVENT_OLED_OK:

        strncpy_P(
            buffer,
            PSTR("OLED diagnostic online"),
            size);

        break;


      case EVENT_OLED_FAIL:

        strncpy_P(
            buffer,
            PSTR("OLED diagnostic not detected"),
            size);

        break;


      case EVENT_STARTUP:

      default:

        strncpy_P(
            buffer,
            PSTR("System starting"),
            size);

        break;
    }


    buffer[size - 1] =
        '\0';
  }


  void printEventToSerial(
      EventCode code,
      int16_t value) const {


    char line[41];


    formatEvent(
        code,
        value,
        line,
        sizeof(line));


    Serial.println(
        line);
  }


  // ---------------------------------------------------------------------------
  // Display object
  // ---------------------------------------------------------------------------

  Adafruit_ILI9341 tft_;


  // Graph cursors
  uint16_t busyGraphX_;

  uint16_t ramGraphX_;


  // Console
  uint8_t consoleRow_;


  Event events_[EVENT_QUEUE_SIZE];

  uint8_t eventHead_;

  uint8_t eventTail_;

  uint8_t eventCount_;


  // Text being drawn ----------------------------------------------------------

  char text_[EVENT_CELLS + 1];
  int16_t textX_;
  int16_t textY_;
  uint16_t textColor_;
  uint8_t textCells_;
  uint8_t textIndex_;


  // Values currently on the screen --------------------------------------------

  int32_t cachedValues_[FIELD_COUNT];
  uint16_t validFields_;
};


#endif
#pragma once

#include <Adafruit_SSD1306.h>

#include "Reading.h"

class Display {
 public:
  Display();
  bool begin();
  void showMessage(const char* text);

  // Se mantiene ADDRESS_SCREEN_MS antes de que showReadings() la reemplace.
  void showAddress(const char* hostname, const String& ip);

  void showReadings(const Reading& reading);

 private:
  Adafruit_SSD1306 oled_;
  uint32_t addressShownAt_ = 0;
  bool showingAddress_ = false;
};

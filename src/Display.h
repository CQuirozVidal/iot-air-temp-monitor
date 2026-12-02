#pragma once

#include <Adafruit_SSD1306.h>

#include "Reading.h"

// Muestra mensajes y lecturas de sensores en la pantalla OLED.
class Display {
 public:
  Display();

  // Inicializa la pantalla y deja configurado el texto. Devuelve false si no responde en el bus I2C.
  bool begin();

  // Muestra un mensaje de texto en la pantalla, borrando lo anterior.
  void showMessage(const char* text);

  // Se mantiene ADDRESS_SCREEN_MS antes de que showReadings() la reemplace.
  void showAddress(const char* hostname, const String& ip);

  // Muestra la última lectura de sensores, con su calidad y estado de la habitación.
  void showReadings(const Reading& reading);

 private:

  Adafruit_SSD1306 oled_;
  // Momento (millis) en que se mostró la dirección, y si sigue en pantalla.
  uint32_t addressShownAt_ = 0;
  bool showingAddress_ = false;
};

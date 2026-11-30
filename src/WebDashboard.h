#pragma once

#include <ESP8266WebServer.h>

#include "Reading.h"

// Sirve data/index.html (LittleFS) y la última lectura en /api como JSON.
class WebDashboard {
 public:
  WebDashboard();
  void begin(const char* hostname);
  void update();
  void setReading(const Reading& reading) { reading_ = reading; }

 private:
  void handleRoot();
  void handleApi();

  ESP8266WebServer server_;
  Reading reading_;
};

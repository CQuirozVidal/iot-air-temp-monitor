#pragma once

#include <Arduino.h>

struct Reading {
  float temperature = NAN;
  float humidity = NAN;
  int air = 0;      // Lectura cruda de A0 (0-1023).
  float co2 = NAN;  // CO2 estimado, en ppm.
  const char* airLevel = "--";
  bool dhtOk = false;
};

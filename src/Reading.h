#pragma once

#include <Arduino.h>

// Ordenado de mejor a peor: el estado de la habitación es el máximo de las tres variables.
enum class Quality : uint8_t { Unknown, Good, Fair, Bad };

const char* qualityLabel(Quality quality);

struct Reading {
  float temperature = NAN;
  float humidity = NAN;
  int air = 0;      // Lectura cruda de A0 (0-1023).
  float co2 = NAN;  // CO2 estimado, en ppm.
  bool dhtOk = false;

  Quality co2Quality = Quality::Unknown;
  Quality temperatureQuality = Quality::Unknown;
  Quality humidityQuality = Quality::Unknown;

  Quality room = Quality::Unknown;  // Peor de las tres.
  const char* roomCause = "--";     // Variable que define el estado de la habitación.
};
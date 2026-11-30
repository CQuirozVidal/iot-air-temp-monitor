#pragma once

#include <DHT.h>

#include "Reading.h"

class Sensors {
 public:
  Sensors();
  void begin();
  Reading read();

 private:
  float estimateCo2(int raw);
  static const char* classifyCo2(float ppm);

  DHT dht_;
  float r0_ = 0.0f;
  float cleanAirRatio_;
};

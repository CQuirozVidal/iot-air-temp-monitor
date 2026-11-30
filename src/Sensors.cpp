#include "Sensors.h"

#include <math.h>

#include "config.h"

Sensors::Sensors() : dht_(config::DHT_PIN, DHT22) {
  // Rs/R0 que la curva asigna al aire limpio.
  cleanAirRatio_ = powf(config::CLEAN_AIR_PPM / config::MQ135_CURVE_A, 1.0f / config::MQ135_CURVE_B);
}

void Sensors::begin() {
  dht_.begin();
}

Reading Sensors::read() {
  Reading reading;
  reading.air = analogRead(config::MQ135_PIN);
  reading.co2 = estimateCo2(reading.air);
  reading.airLevel = classifyCo2(reading.co2);

  float t = dht_.readTemperature();
  float h = dht_.readHumidity();
  reading.dhtOk = !isnan(t) && !isnan(h);

  if (reading.dhtOk) {
    reading.temperature = t + config::TEMP_OFFSET;
    reading.humidity = constrain(h + config::HUMIDITY_OFFSET, 0.0f, 100.0f);
  }
  return reading;
}

float Sensors::estimateCo2(int raw) {
  float vSensor = raw / 1023.0f * config::ADC_MAX_VOLTS * config::MQ135_DIVIDER_RATIO;
  if (vSensor < 0.05f) return NAN;

  float rs = config::MQ135_RL_KOHM * (config::MQ135_SUPPLY_VOLTS - vSensor) / vSensor;

  // Sin aire de referencia, R0 se aprende: la Rs más alta vista corresponde al aire más limpio.
  // Se reinicia en cada arranque.
  float r0Candidate = rs / cleanAirRatio_;
  if (r0Candidate > r0_) r0_ = r0Candidate;

  return config::MQ135_CURVE_A * powf(rs / r0_, config::MQ135_CURVE_B);
}

const char* Sensors::classifyCo2(float ppm) {
  if (isnan(ppm)) return "--";
  if (ppm <= config::CO2_GOOD_MAX) return "Buena";
  if (ppm <= config::CO2_MODERATE_MAX) return "Moderada";
  if (ppm <= config::CO2_BAD_MAX) return "Mala";
  return "Muy mala";
}

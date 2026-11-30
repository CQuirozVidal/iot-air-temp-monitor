#include "Sensors.h"

#include <math.h>

#include "config.h"

const char* qualityLabel(Quality quality) {
  switch (quality) {
    case Quality::Good: return "Buena";
    case Quality::Fair: return "Regular";
    case Quality::Bad: return "Mala";
    default: return "--";
  }
}

namespace {

Quality rateCo2(float ppm) {
  if (isnan(ppm)) return Quality::Unknown;
  if (ppm <= config::CO2_GOOD_MAX) return Quality::Good;
  if (ppm <= config::CO2_FAIR_MAX) return Quality::Fair;
  return Quality::Bad;
}

Quality rateTemperature(float c) {
  if (c >= config::TEMP_GOOD_MIN && c <= config::TEMP_GOOD_MAX) return Quality::Good;
  if (c >= config::TEMP_FAIR_MIN && c <= config::TEMP_FAIR_MAX) return Quality::Fair;
  return Quality::Bad;
}

Quality rateHumidity(float h) {
  if (h >= config::HUM_GOOD_MIN && h <= config::HUM_GOOD_MAX) return Quality::Good;
  if (h >= config::HUM_FAIR_MIN && h <= config::HUM_FAIR_MAX) return Quality::Fair;
  return Quality::Bad;
}

}  // namespace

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
  reading.co2Quality = rateCo2(reading.co2);

  float t = dht_.readTemperature();
  float h = dht_.readHumidity();
  reading.dhtOk = !isnan(t) && !isnan(h);

  if (reading.dhtOk) {
    reading.temperature = t + config::TEMP_OFFSET;
    reading.humidity = constrain(h + config::HUMIDITY_OFFSET, 0.0f, 100.0f);
    reading.temperatureQuality = rateTemperature(reading.temperature);
    reading.humidityQuality = rateHumidity(reading.humidity);
  }

  rateRoom(reading);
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

// El estado de la habitación es la peor de las tres variables; sin DHT22 se evalúa solo el CO2.
void Sensors::rateRoom(Reading& reading) {
  reading.room = reading.co2Quality;
  reading.roomCause = "CO2";

  if (reading.temperatureQuality > reading.room) {
    reading.room = reading.temperatureQuality;
    reading.roomCause = "temperatura";
  }
  if (reading.humidityQuality > reading.room) {
    reading.room = reading.humidityQuality;
    reading.roomCause = "humedad";
  }
  if (reading.room == Quality::Good) {
    reading.roomCause = "todo en rango";
  }
}
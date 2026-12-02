#include "Sensors.h"

#include <math.h>

#include "config.h"

/**
 * @brief Texto en español. Ver la declaración en Reading.h.
 */
const char* qualityLabel(Quality quality) {
  switch (quality) {
    case Quality::Good: return "Buena";
    case Quality::Fair: return "Regular";
    case Quality::Bad: return "Mala";
    default: return "--";
  }
}

namespace {

/**
 * @brief Clasifica el CO2 estimado según los umbrales de config.h.
 *
 * @param ppm CO2 estimado, o NAN si no se pudo calcular.
 * @return Quality::Unknown si no hay dato; si no, Good, Fair o Bad.
 */
Quality rateCo2(float ppm) {
  if (isnan(ppm)) return Quality::Unknown;
  if (ppm <= config::CO2_GOOD_MAX) return Quality::Good;
  if (ppm <= config::CO2_FAIR_MAX) return Quality::Fair;
  return Quality::Bad;
}

/**
 * @brief Clasifica la temperatura según los rangos de confort interior habituales.
 *
 * @param c Temperatura en grados Celsius.
 */
Quality rateTemperature(float c) {
  if (c >= config::TEMP_GOOD_MIN && c <= config::TEMP_GOOD_MAX) return Quality::Good;
  if (c >= config::TEMP_FAIR_MIN && c <= config::TEMP_FAIR_MAX) return Quality::Fair;
  return Quality::Bad;
}

/**
 * @brief Clasifica la humedad relativa según los rangos de confort interior habituales.
 *
 * @param h Humedad relativa en %.
 */
Quality rateHumidity(float h) {
  if (h >= config::HUM_GOOD_MIN && h <= config::HUM_GOOD_MAX) return Quality::Good;
  if (h >= config::HUM_FAIR_MIN && h <= config::HUM_FAIR_MAX) return Quality::Fair;
  return Quality::Bad;
}

}  // namespace

/**
 * @brief Crea los sensores y precalcula la relación Rs/R0 del aire limpio.
 *
 * La curva del fabricante es ppm = A * (Rs/R0)^B. Despejando Rs/R0 para los ppm
 * del aire limpio (CLEAN_AIR_PPM) se obtiene la relación que debe tener el sensor
 * cuando no hay contaminación. Se usa luego para aprender R0.
 */
Sensors::Sensors() : dht_(config::DHT_PIN, DHT22) {
  cleanAirRatio_ = powf(config::CLEAN_AIR_PPM / config::MQ135_CURVE_A, 1.0f / config::MQ135_CURVE_B);
}

/**
 * @brief Inicializa el DHT22. El MQ135 no necesita inicialización: A0 es entrada analógica.
 */
void Sensors::begin() {
  dht_.begin();
}

/**
 * @brief Lee ambos sensores, aplica la calibración y evalúa la calidad de la habitación.
 *
 * Si falla el DHT22, dhtOk queda en false pero el MQ135 se lee igual,
 * porque es independiente.
 *
 * @return Lectura completa con valores calibrados y su calidad.
 */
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

/**
 * @brief Estima el CO2 (ppm) a partir de la lectura cruda del ADC del MQ135.
 *
 * 1) Convierte la lectura en el voltaje real que entrega el sensor.
 * 2) Con ese voltaje calcula la resistencia del sensor (Rs), que baja cuando hay más gas.
 * 3) Compara Rs con R0 (la resistencia en el aire limpio) y convierte la diferencia
 *    en ppm con la curva del fabricante.
 *
 * @param raw Lectura de A0, entre 0 y 1023.
 * @return CO2 estimado en ppm, o NAN si el voltaje es demasiado bajo para calcular
 *         (sensor desconectado).
 */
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

/**
 * @brief Calcula el estado de la habitación como la peor de las tres variables.
 *
 * Funciona comparando los valores del enum Quality, que está ordenado de mejor
 * a peor (Unknown, Good, Fair, Bad). Si falta el DHT22, solo cuenta el CO2.
 * También guarda cuál variable causa el estado, para mostrarlo en pantalla.
 *
 * @param reading Lectura con las calidades individuales ya calculadas.
 */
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
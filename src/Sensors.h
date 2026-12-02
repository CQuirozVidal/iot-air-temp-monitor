#pragma once

#include <DHT.h>

#include "Reading.h"

/**
 * @brief Lee el DHT22 (temperatura y humedad) y el MQ135 (calidad del aire).
 *
 * Aplica la calibración, estima el CO2 y evalúa la calidad de cada variable
 * y de la habitación completa.
 */
class Sensors {
 public:
  Sensors();

  void begin();

  /**
   * @brief Lee ambos sensores y devuelve el resultado calibrado y evaluado.
   *
   * Si el DHT22 falla, dhtOk queda en false pero el MQ135 se lee igual.
   */
  Reading read();

 private:
  /** @brief Convierte la lectura cruda del MQ135 en CO2 estimado (ppm), o NAN si no se puede. */
  float estimateCo2(int raw);

  static void rateRoom(Reading& reading);
  DHT dht_; // Controlador del DHT22, que se inicializa en begin().
  float r0_ = 0.0f; // Resistencia del MQ135 en aire limpio (R0). Se aprende en ejecución; 0 hasta la primera lectura.
  float cleanAirRatio_; // Relación Rs/R0 que la curva del fabricante asigna al aire limpio. La calcula el constructor.
};
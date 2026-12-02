#pragma once

#include <Arduino.h>

/**
 * @brief Calidad de una variable.
 *
 * El orden importa: va de mejor a peor, y el estado de la habitación se calcula
 * comparando estos valores (ver Sensors::rateRoom).
 * Unknown significa sin dato, por ejemplo cuando el sensor no respondió.
 */
enum class Quality : uint8_t { Unknown, Good, Fair, Bad };

/**
 * @brief Devuelve el texto en español de una calidad.
 *
 * Definida en Sensors.cpp.
 *
 * @param quality Calidad a convertir.
 * @return "Buena", "Regular", "Mala" o "--" si no hay dato.
 */
const char* qualityLabel(Quality quality);

/**
 * @brief Resultado de una lectura de los sensores, ya calibrado y evaluado.
 *
 * Es el dato que comparten la pantalla, el servidor web y MQTT.
 * Mientras dhtOk sea false, temperature y humidity no son válidas.
 */
struct Reading {
  float temperature = NAN;  // Temperatura en °C, calibrada con TEMP_OFFSET.
  float humidity = NAN; // Humedad relativa en %, calibrada con HUMIDITY_OFFSET.
  int air = 0; // Lectura cruda del MQ135, entre 0 y 1023.
  float co2 = NAN; // CO2 estimado en ppm, calculado a partir de la lectura del MQ135.
  bool dhtOk = false; // true si la lectura del DHT22 fue válida; false si el sensor no respondió o devolvió NAN.

  Quality co2Quality = Quality::Unknown;          
  Quality temperatureQuality = Quality::Unknown;  
  Quality humidityQuality = Quality::Unknown;     

  Quality room = Quality::Unknown; // Estado de la habitación, calculado como la peor de las tres variables.
  const char* roomCause = "--";  // Variable que causa el estado de la habitación (CO2, temperatura o humedad). 
};
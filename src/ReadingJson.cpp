#include "ReadingJson.h"

#include <Arduino.h>

/**
 * @brief Serializa una lectura al JSON compartido por /api y MQTT.
 *
 * @param reading Lectura a serializar.
 * @param buffer Destino del texto JSON.
 * @param size Tamaño del buffer en bytes.
 * @return Cantidad de caracteres escritos, o 0 si el JSON no cabe en el buffer.
 */
size_t formatReadingJson(const Reading& reading, char* buffer, size_t size) {
  // JSON no admite NaN: si falta el dato se envía 0, y el cliente debe revisar dhtOk (y que co2 sea mayor que 0) antes de usar el valor.
  int written = snprintf(
      buffer, size,
      "{\"temperature\":%.1f,\"humidity\":%.1f,\"air\":%d,\"co2\":%.0f,\"dhtOk\":%s,"
      "\"co2Level\":\"%s\",\"temperatureLevel\":\"%s\",\"humidityLevel\":\"%s\","
      "\"room\":\"%s\",\"roomCause\":\"%s\"}",
      reading.dhtOk ? reading.temperature : 0.0f,
      reading.dhtOk ? reading.humidity : 0.0f,
      reading.air,
      isnan(reading.co2) ? 0.0f : reading.co2,
      reading.dhtOk ? "true" : "false",
      qualityLabel(reading.co2Quality),
      qualityLabel(reading.temperatureQuality),
      qualityLabel(reading.humidityQuality),
      qualityLabel(reading.room),
      reading.roomCause);

  // snprintf devuelve el largo que HABRÍA escrito: si es >= size, el texto quedó cortado.
  return (written > 0 && static_cast<size_t>(written) < size) ? written : 0;
}
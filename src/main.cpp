/**
 * @file main.cpp
 * @brief Monitor de temperatura y humedad con DHT22 sobre NodeMCU ESP8266
 *
 * Lee el sensor cada 2 segundos, aplica offsets de calibración
 * respecto a un medidor de referencia e imprime los valores
 * por el monitor serie a 115200 baudios
 */

#include <Arduino.h>
#include <DHT.h>

/**
 * @brief Pin de datos del DHT22
 *
 * D5 corresponde al GPIO14 del ESP8266. Se evitan D3 (GPIO0) y D4 (GPIO2)
 * porque son pines de arranque con pull-up integrada en la placa,
 * lo que interfiere con la señal del sensor
 */
constexpr uint8_t DHT_PIN = D5;

/**
 * @brief Instancia del sensor DHT22 conectado a DHT_PIN
 */
DHT dht(DHT_PIN, DHT22);

/**
 * @brief Offsets de calibración respecto al medidor de referencia
 *
 * Se calculan como (valor de referencia - valor del DHT22)
 * Temperatura en grados Celsius, humedad en puntos porcentuales
 */
constexpr float TEMP_OFFSET = 1.5f;
constexpr float HUMIDITY_OFFSET = -18.0f;

/**
 * @brief Intervalo mínimo entre lecturas, en milisegundos
 *
 * El DHT22 no entrega datos nuevos con una frecuencia mayor a 0.5 Hz
 */
constexpr uint32_t READ_INTERVAL_MS = 2000;

/**
 * @brief Inicializa el puerto serie y el sensor
 */
void setup() {
  Serial.begin(115200);
  dht.begin();
}

/**
 * @brief Lee el sensor, aplica la calibración e imprime el resultado
 *
 * Si la lectura falla (cable suelto, sensor sin alimentación),
 * informa el error y reintenta en el siguiente ciclo
 */
void loop() {
  delay(READ_INTERVAL_MS);

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("DHT22 read failed");
    return;
  }

  /* Aplica los offsets y limita la humedad al rango físico 0-100 % */
  t += TEMP_OFFSET;
  h = constrain(h + HUMIDITY_OFFSET, 0.0f, 100.0f);

  Serial.printf("T: %.1f C  H: %.1f %%\n", t, h);
}
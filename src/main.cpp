/**
 * @file main.cpp
 * @brief Monitor de temperatura, humedad y calidad del aire sobre NodeMCU ESP8266
 *
 * Lee el DHT22 y el MQ135 cada 2 segundos, aplica offsets de calibración
 * al DHT22 e imprime los valores por el monitor serie a 115200 baudios
 */

#include <Arduino.h>
#include <DHT.h>

/**
 * @brief Pin de datos del DHT22.
 *
 * D5 corresponde al GPIO14 del ESP8266. Se evitan D3 (GPIO0) y D4 (GPIO2)
 * porque son pines de arranque con pull-up integrada en la placa,
 * lo que interfiere con la señal del sensor
 */
constexpr uint8_t DHT_PIN = D5;

/**
 * @brief Pin analógico del MQ135.
 *
 * La salida AO del MQ135 (0-5 V) pasa por un divisor 10k/20k que la
 * reduce a 0-3.3 V, el rango que acepta A0 en la NodeMCU
 */
constexpr uint8_t MQ135_PIN = A0;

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
 * @brief Umbrales del MQ135 sobre la lectura cruda de A0 (0-1023).
 *
 * Valores iniciales aproximados. Ajustar observando la lectura
 * en aire limpio una vez que el sensor esté estable.
 */
constexpr int AIR_GOOD_MAX = 300;
constexpr int AIR_MODERATE_MAX = 500;

/**
 * @brief Intervalo mínimo entre lecturas, en milisegundos.
 *
 * El DHT22 no entrega datos nuevos con una frecuencia mayor a 0.5 Hz.
 */
constexpr uint32_t READ_INTERVAL_MS = 2000;

/**
 * @brief Clasifica la lectura cruda del MQ135 en un nivel de calidad.
 *
 * @param raw Lectura de A0, entre 0 y 1023.
 * @return Texto con el nivel: "Buena", "Moderada" o "Mala".
 */
const char* classifyAir(int raw) {
  if (raw <= AIR_GOOD_MAX) return "Buena";
  if (raw <= AIR_MODERATE_MAX) return "Moderada";
  return "Mala";
}

/**
 * @brief Inicializa el puerto serie y el sensor DHT22.
 *
 * A0 no necesita configuración: es entrada analógica por defecto.
 */
void setup() {
  Serial.begin(115200);
  dht.begin();
}

/**
 * @brief Lee ambos sensores, aplica la calibración e imprime el resultado.
 *
 * Si falla el DHT22 se informa el error, pero el MQ135 se sigue
 * leyendo porque es independiente.
 */
void loop() {
  delay(READ_INTERVAL_MS);

  /* Lectura del MQ135 */
  int air = analogRead(MQ135_PIN);
  Serial.printf("Aire: %d (%s)  ", air, classifyAir(air));

  /* Lectura del DHT22 */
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
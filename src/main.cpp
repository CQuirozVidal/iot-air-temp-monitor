/**
 * @file main.cpp
 * @brief Monitor de temperatura, humedad y calidad del aire sobre NodeMCU ESP8266.
 *
 * Lee el DHT22 y el MQ135 cada 2 segundos, aplica offsets de calibración
 * al DHT22, muestra los valores en una pantalla OLED SSD1306 de 128x32
 * y los imprime por el monitor serie a 115200 baudios.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

/**
 * @brief Pin de datos del DHT22.
 *
 * D5 corresponde al GPIO14 del ESP8266. Se evitan D3 (GPIO0) y D4 (GPIO2)
 * porque son pines de arranque con pull-up integrada en la placa,
 * lo que interfiere con la señal del sensor.
 */
constexpr uint8_t DHT_PIN = D5;

/**
 * @brief Pin analógico del MQ135.
 *
 * La salida AO del MQ135 (0-5 V) pasa por un divisor 10k/20k que la
 * reduce a 0-3.3 V, el rango que acepta A0 en la NodeMCU.
 */
constexpr uint8_t MQ135_PIN = A0;

/**
 * @brief Configuración de la pantalla OLED SSD1306.
 *
 * Se comunica por I2C: SDA en D2 (GPIO4) y SCL en D1 (GPIO5),
 * los pines I2C por defecto del ESP8266.
 */
constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 32;
constexpr uint8_t OLED_ADDRESS = 0x3C;

/**
 * @brief Instancias de los periféricos.
 *
 * El -1 indica que la pantalla no tiene pin de reset conectado.
 */
DHT dht(DHT_PIN, DHT22);
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);

/**
 * @brief Offsets de calibración respecto al medidor de referencia.
 *
 * Se calculan como (valor de referencia - valor del DHT22).
 * Temperatura en grados Celsius, humedad en puntos porcentuales.
 */
constexpr float TEMP_OFFSET = 1.5f;
constexpr float HUMIDITY_OFFSET = -18.0f;

/**
 * @brief Umbrales del MQ135 sobre la lectura cruda de A0 (0-1023).
 *
 * Valores provisionales. Ajustar con la línea base medida en aire limpio.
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
 * @brief Dibuja las lecturas en la pantalla OLED.
 *
 * Con tamaño de texto 1 cada línea ocupa 8 píxeles de alto,
 * así que en 32 píxeles caben 4 líneas.
 *
 * @param t Temperatura calibrada en grados Celsius.
 * @param h Humedad calibrada en porcentaje.
 * @param air Lectura cruda del MQ135.
 * @param dhtOk Indica si la lectura del DHT22 fue válida.
 */
void showReadings(float t, float h, int air, bool dhtOk) {
  display.clearDisplay();
  display.setCursor(0, 0);

  if (dhtOk) {
    display.printf("Temp: %.1f C\n", t);
    display.printf("Hum:  %.1f %%\n", h);
  } else {
    display.println("DHT22 error");
    display.println();
  }

  display.printf("Aire: %d\n", air);
  display.printf("Nivel: %s", classifyAir(air));

  /* Envía el buffer a la pantalla: sin esto no se ve nada */
  display.display();
}

/**
 * @brief Inicializa el puerto serie, el DHT22 y la pantalla OLED.
 *
 * Si la pantalla no responde en el bus I2C, se informa por serie
 * y el programa sigue funcionando sin ella.
 */
void setup() {
  Serial.begin(115200);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("SSD1306 not found");
  }

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Iniciando...");
  display.display();
}

/**
 * @brief Lee ambos sensores, aplica la calibración y muestra el resultado.
 *
 * Si falla el DHT22 se informa el error, pero el MQ135 se sigue
 * leyendo y mostrando porque es independiente.
 */
void loop() {
  delay(READ_INTERVAL_MS);

  /* Lectura del MQ135 */
  int air = analogRead(MQ135_PIN);

  /* Lectura del DHT22 */
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  bool dhtOk = !isnan(t) && !isnan(h);

  if (dhtOk) {
    /* Aplica los offsets y limita la humedad al rango físico 0-100 % */
    t += TEMP_OFFSET;
    h = constrain(h + HUMIDITY_OFFSET, 0.0f, 100.0f);
    Serial.printf("Aire: %d (%s)  T: %.1f C  H: %.1f %%\n", air, classifyAir(air), t, h);
  } else {
    Serial.printf("Aire: %d (%s)  DHT22 read failed\n", air, classifyAir(air));
  }

  showReadings(t, h, air, dhtOk);
}
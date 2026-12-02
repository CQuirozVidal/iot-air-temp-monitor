/**
 * @file main.cpp
 * @brief Punto de entrada del monitor de ambiente.
 *
 * Lee temperatura, humedad y calidad del aire, y los muestra en una pantalla OLED,
 * en un dashboard web local y por MQTT. Un LED RGB indica el estado de la conexión.
 *
 * Este archivo solo coordina: cada módulo tiene una responsabilidad y main decide
 * cuándo se llama a cada uno.
 */

#include <Arduino.h>

#include "Display.h"
#include "MqttPublisher.h"
#include "Sensors.h"
#include "StatusLed.h"
#include "WebDashboard.h"
#include "WifiLink.h"
#include "config.h"
#include "secrets.h"

/**
 * MQTT_HOST (IP o nombre del broker) se define en secrets.h.
 * Si falta, se usa un valor vacío y MQTT queda desactivado.
 */
#ifndef MQTT_HOST
#define MQTT_HOST ""
#endif

/**
 * @name Módulos
 * Un objeto por responsabilidad.
 */
Sensors sensors;       // Lectura y calibración de los sensores. 
Display display;       // Pantalla OLED. 
StatusLed led;         // LED de estado de la conexión. 
WifiLink wifi;         // Conexión WiFi. 
WebDashboard web;      // Servidor web local. 
MqttPublisher mqtt;    // Publicación en el broker MQTT. 

uint32_t lastReadAt = 0; // Momento (millis) de la última lectura de sensores. 

/**
 * @brief Imprime una lectura por el monitor serie.
 *
 * Muestra el estado de la habitación y su causa, y el valor y la calidad de cada variable.
 * Si el DHT22 falló, informa el error en lugar de temperatura y humedad.
 *
 * @param reading Lectura a imprimir.
 */
void logReading(const Reading& reading) {
  Serial.printf("Habitacion: %s (%s)  CO2: ~%.0f ppm (%s)", qualityLabel(reading.room), reading.roomCause,
                reading.co2, qualityLabel(reading.co2Quality));
  if (reading.dhtOk) {
    Serial.printf("  T: %.1f C (%s)  H: %.1f %% (%s)\n", reading.temperature,
                  qualityLabel(reading.temperatureQuality), reading.humidity,
                  qualityLabel(reading.humidityQuality));
  } else {
    Serial.println("  DHT22 read failed");
  }
}

/**
 * @brief Inicializa los módulos. Se ejecuta una vez al arrancar.
 *
 * WiFi, servidor web y MQTT solo se configuran aquí: la conexión real avanza
 * en segundo plano mientras loop() sigue funcionando.
 */
void setup() {
  Serial.begin(115200);

  led.begin();
  sensors.begin();

  if (!display.begin()) {
    Serial.println("SSD1306 not found");
  }
  display.showMessage("Iniciando...");

  wifi.begin(WIFI_SSID, WIFI_PASSWORD, config::HOSTNAME);
  web.begin(config::HOSTNAME);
  mqtt.begin(MQTT_HOST);
}

/**
 * @brief Bucle principal. Se repite sin pausa mientras el dispositivo está encendido.
 *
 * No usa delay(): WiFi, LED, servidor web y MQTT se atienden en cada vuelta, y los
 * sensores se leen solo cuando pasó READ_INTERVAL_MS desde la última lectura.
 */
void loop() {
  wifi.update();
  led.setState(wifi.state());
  led.update();
  web.update();
  mqtt.update(wifi.state() == LinkState::Local || wifi.state() == LinkState::Aws);

  // Al conectarse, muestra cómo acceder al dashboard.
  if (wifi.consumeConnected()) {
    display.showAddress(config::HOSTNAME, wifi.ip());
  }

  if (millis() - lastReadAt >= config::READ_INTERVAL_MS) {
    lastReadAt = millis();
    Reading reading = sensors.read();
    logReading(reading);
    web.setReading(reading);
    display.showReadings(reading);
    mqtt.publish(reading);
  }
}
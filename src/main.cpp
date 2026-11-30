#include <Arduino.h>

#include "Display.h"
#include "Sensors.h"
#include "StatusLed.h"
#include "WebDashboard.h"
#include "WifiLink.h"
#include "config.h"
#include "secrets.h"

Sensors sensors;
Display display;
StatusLed led;
WifiLink wifi;
WebDashboard web;

uint32_t lastReadAt = 0;

void logReading(const Reading& reading) {
  if (reading.dhtOk) {
    Serial.printf("Aire: %d  CO2: ~%.0f ppm (%s)  T: %.1f C  H: %.1f %%\n", reading.air,
                  reading.co2, reading.airLevel, reading.temperature, reading.humidity);
  } else {
    Serial.printf("Aire: %d  CO2: ~%.0f ppm (%s)  DHT22 read failed\n", reading.air,
                  reading.co2, reading.airLevel);
  }
}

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
}

// Sin delay(): WiFi, LED y web se atienden en cada vuelta; sensores cada READ_INTERVAL_MS.
void loop() {
  wifi.update();
  led.setState(wifi.state());
  led.update();
  web.update();

  if (wifi.consumeConnected()) {
    display.showAddress(config::HOSTNAME, wifi.ip());
  }

  if (millis() - lastReadAt >= config::READ_INTERVAL_MS) {
    lastReadAt = millis();
    Reading reading = sensors.read();
    logReading(reading);
    web.setReading(reading);
    display.showReadings(reading);
  }
}

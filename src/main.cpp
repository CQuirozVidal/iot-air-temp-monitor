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
  Serial.printf("Habitacion: %s (%s)  CO2: ~%.0f ppm (%s)", qualityLabel(reading.room), reading.roomCause,
                reading.co2, qualityLabel(reading.co2Quality));
  if (reading.dhtOk) {
    Serial.printf("  T: %.1f C (%s)  H: %.1f %% (%s)\n", reading.temperature,
                  qualityLabel(reading.temperatureQuality), reading.humidity, qualityLabel(reading.humidityQuality));
  } else {
    Serial.println("  DHT22 read failed");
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

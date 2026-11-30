#include "WebDashboard.h"

#include <ESP8266mDNS.h>
#include <LittleFS.h>

WebDashboard::WebDashboard() : server_(80) {}

void WebDashboard::begin(const char* hostname) {
  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed");
  }

  server_.on("/", [this]() { handleRoot(); });
  server_.on("/api", [this]() { handleApi(); });
  server_.begin();

  if (MDNS.begin(hostname)) {
    MDNS.addService("http", "tcp", 80);
  } else {
    Serial.println("mDNS failed to start");
  }
}

void WebDashboard::update() {
  server_.handleClient();
  MDNS.update();
}

void WebDashboard::handleRoot() {
  File file = LittleFS.open("/index.html", "r");
  if (!file) {
    server_.send(500, "text/plain", "index.html not found in LittleFS. Run 'Upload Filesystem Image'.");
    return;
  }
  server_.streamFile(file, "text/html");
  file.close();
}

void WebDashboard::handleApi() {
  char json[320];
  snprintf(json, sizeof(json),
           "{\"temperature\":%.1f,\"humidity\":%.1f,\"air\":%d,\"co2\":%.0f,\"dhtOk\":%s,"
           "\"co2Level\":\"%s\",\"temperatureLevel\":\"%s\",\"humidityLevel\":\"%s\","
           "\"room\":\"%s\",\"roomCause\":\"%s\"}",
           reading_.dhtOk ? reading_.temperature : 0.0f,
           reading_.dhtOk ? reading_.humidity : 0.0f,
           reading_.air,
           isnan(reading_.co2) ? 0.0f : reading_.co2,
           reading_.dhtOk ? "true" : "false",
           qualityLabel(reading_.co2Quality),
           qualityLabel(reading_.temperatureQuality),
           qualityLabel(reading_.humidityQuality),
           qualityLabel(reading_.room),
           reading_.roomCause);
  server_.send(200, "application/json", json);
}

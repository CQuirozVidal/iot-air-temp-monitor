#pragma once

#include <ESP8266WiFi.h>
#include <PubSubClient.h>

#include "Reading.h"

// Publica cada lectura en el broker MQTT y reconecta sin bloquear el loop.
class MqttPublisher {
 public:
  MqttPublisher();

  // Configura el broker. Un host vacío desactiva MQTT.
  void begin(const char* host);

  // Llamar en cada vuelta del loop; solo intenta conectar con WiFi disponible.
  void update(bool wifiConnected);

  // Publica la lectura en formato JSON. Se descarta si no hay conexión con el broker.
  void publish(const Reading& reading);

 private:
  // net_ aporta la conexión TCP; client_ habla el protocolo MQTT sobre ella.
  WiFiClient net_;
  PubSubClient client_;

  bool enabled_ = false;

  // Momento (millis) del último intento de conexión; 0 significa que nunca se intentó.
  uint32_t lastAttemptAt_ = 0;
};
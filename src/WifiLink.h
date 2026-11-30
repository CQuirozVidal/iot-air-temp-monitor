#pragma once

#include <ESP8266WiFi.h>

#include "LinkState.h"

class WifiLink {
 public:
  void begin(const char* ssid, const char* password, const char* hostname);
  void update();

  LinkState state() const { return state_; }

  // true una sola vez después de cada conexión.
  bool consumeConnected();

  String ip() const { return WiFi.localIP().toString(); }

 private:
  void restartRadio();

  const char* ssid_ = nullptr;
  const char* password_ = nullptr;
  const char* hostname_ = nullptr;

  // Deben vivir mientras exista el objeto: al destruirse se desregistran.
  WiFiEventHandler onGotIp_;
  WiFiEventHandler onDisconnected_;

  bool connected_ = false;
  bool connectedEvent_ = false;
  LinkState state_ = LinkState::Connecting;
  uint32_t attemptAt_ = 0;
};

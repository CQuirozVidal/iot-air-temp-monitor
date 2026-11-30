#include "WifiLink.h"

#include "config.h"

void WifiLink::begin(const char* ssid, const char* password, const char* hostname) {
  ssid_ = ssid;
  password_ = password;
  hostname_ = hostname;

  WiFi.persistent(false);  // Evita escribir la flash en cada begin().
  WiFi.setAutoReconnect(true);

  onGotIp_ = WiFi.onStationModeGotIP([this](const WiFiEventStationModeGotIP&) {
    connected_ = true;
  });
  onDisconnected_ = WiFi.onStationModeDisconnected([this](const WiFiEventStationModeDisconnected& event) {
    connected_ = false;
    Serial.printf("WiFi disconnected, reason: %d\n", event.reason);
  });

  restartRadio();
}

void WifiLink::update() {
  const uint32_t now = millis();
  const bool online = state_ == LinkState::Local || state_ == LinkState::Aws;

  if (connected_) {
    if (!online) {
      state_ = LinkState::Local;
      connectedEvent_ = true;
      Serial.printf("WiFi connected, IP: %s\n", ip().c_str());
    }
    return;
  }

  if (online) {
    state_ = LinkState::Connecting;
    attemptAt_ = now;
    Serial.println("WiFi lost, reconnecting...");
  } else if (state_ == LinkState::Connecting && now - attemptAt_ >= config::WIFI_TIMEOUT_MS) {
    state_ = LinkState::NoSignal;
    Serial.println("WiFi not available");
  } else if (state_ == LinkState::NoSignal &&
             now - attemptAt_ >= config::WIFI_TIMEOUT_MS + config::WIFI_RETRY_MS) {
    Serial.println("Retrying WiFi...");
    restartRadio();
    state_ = LinkState::Connecting;
  }
}

bool WifiLink::consumeConnected() {
  bool event = connectedEvent_;
  connectedEvent_ = false;
  return event;
}

// Reiniciar la radio descarta el canal y BSSID de la conexión anterior;
// sin esto no reconecta si el hotspot vuelve en otro canal.
// No se usa WiFi.disconnect(): borra la configuración e interfiere con la reconexión automática.
void WifiLink::restartRadio() {
  WiFi.mode(WIFI_OFF);
  delay(100);
  WiFi.mode(WIFI_STA);
  WiFi.hostname(hostname_);
  WiFi.begin(ssid_, password_);
  attemptAt_ = millis();
}

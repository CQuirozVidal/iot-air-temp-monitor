#include "WifiLink.h"

#include "config.h"

/**
 * @brief Registra los avisos de conexión del chip y arranca la conexión sin bloquear.
 *
 * El chip avisa por eventos cuando obtiene IP (conectó) y cuando pierde la conexión;
 * esos avisos actualizan connected_, que update() lee en cada vuelta del loop.
 *
 * @param ssid Nombre de la red WiFi (debe ser de 2.4 GHz).
 * @param password Contraseña de la red.
 * @param hostname Nombre con el que el dispositivo aparece en la red.
 */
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

/**
 * @brief Actualiza el estado de la conexión. Llamar en cada vuelta del loop.
 *
 * Transiciones:
 * - Conectando -> Local: el chip obtuvo IP.
 * - Conectando -> Sin señal: pasó WIFI_TIMEOUT_MS sin conectar.
 * - Sin señal -> Conectando: pasó WIFI_RETRY_MS más y se reinicia la radio.
 * - Local -> Conectando: se perdió la red.
 *
 * Usa millis() en lugar de delay(), para no bloquear el resto del programa.
 */
void WifiLink::update() {
  const uint32_t now = millis();
  const bool online = state_ == LinkState::Local || state_ == LinkState::Aws;

  if (connected_) {
    if (!online) {
      state_ = LinkState::Local;
      connectedEvent_ = true;  // Se consume una sola vez, ver consumeConnected().
      Serial.printf("WiFi connected, IP: %s\n", ip().c_str());
    }
    return;
  }

  // A partir de aquí no hay conexión.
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

/**
 * @brief Indica si el dispositivo se acaba de conectar, una sola vez por conexión.
 *
 * Sirve para ejecutar una acción puntual al conectarse (por ejemplo, mostrar la dirección
 * en pantalla) sin repetirla en cada vuelta del loop.
 *
 * @return true la primera vez que se llama después de conectar; false las siguientes.
 */
bool WifiLink::consumeConnected() {
  bool event = connectedEvent_;
  connectedEvent_ = false;
  return event;
}

/**
 * @brief Apaga y vuelve a encender la radio, y lanza una conexión nueva.
 *
 * Reiniciar la radio descarta el canal y el BSSID (identificador del punto de acceso)
 * de la conexión anterior. Sin esto no reconecta si el hotspot vuelve en otro canal.
 *
 * No se usa WiFi.disconnect(): borra la configuración e interfiere con la
 * reconexión automática del chip.
 */
void WifiLink::restartRadio() {
  WiFi.mode(WIFI_OFF);
  delay(100);  // Da tiempo a que la radio se apague por completo antes de encenderla.
  WiFi.mode(WIFI_STA);
  WiFi.hostname(hostname_);
  WiFi.begin(ssid_, password_);
  attemptAt_ = millis();
}
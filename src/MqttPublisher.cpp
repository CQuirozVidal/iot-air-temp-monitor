#include "MqttPublisher.h"

#include "ReadingJson.h"
#include "config.h"

// PubSubClient necesita un cliente de red; WiFiClient aporta la conexión TCP.
MqttPublisher::MqttPublisher() : client_(net_) {}

/**
 * @brief Configura la conexión con el broker. No se conecta todavía.
 *
 * Si el host está vacío, MQTT queda desactivado y el resto de los métodos no hacen nada.
 * La conexión real ocurre en update(), cuando hay red.
 *
 * @param host IP o nombre del broker MQTT. Vacío o nullptr desactiva MQTT.
 */
void MqttPublisher::begin(const char* host) {
  enabled_ = host != nullptr && host[0] != '\0';
  if (!enabled_) {
    Serial.println("MQTT disabled (MQTT_HOST empty)");
    return;
  }
  client_.setServer(host, config::MQTT_PORT);
  client_.setBufferSize(384);   // El JSON supera el buffer por defecto (256 bytes).
  client_.setSocketTimeout(2);  // Acota el bloqueo de connect() si el broker no responde.
}

/**
 * @brief Mantiene viva la conexión con el broker, reconectando si se cae.
 *
 * Llamar en cada vuelta del loop. Mientras está conectado, loop() procesa los mensajes
 * pendientes y mantiene el keep-alive. Si no, reintenta cada MQTT_RETRY_MS: connect()
 * bloquea hasta el tiempo de espera del socket, y reintentar en cada vuelta congelaría
 * el LED y el servidor web.
 *
 * @param wifiConnected true si hay red; sin red no se intenta conectar.
 */
void MqttPublisher::update(bool wifiConnected) {
  if (!enabled_ || !wifiConnected) return;

  if (client_.connected()) {
    client_.loop();
    return;
  }

  // lastAttemptAt_ == 0 significa "nunca se intentó": el primer intento es inmediato.
  const uint32_t now = millis();
  if (lastAttemptAt_ != 0 && now - lastAttemptAt_ < config::MQTT_RETRY_MS) return;
  lastAttemptAt_ = now;

  // El identificador de cliente debe ser único en el broker; se reutiliza el hostname.
  if (client_.connect(config::HOSTNAME)) {
    Serial.println("MQTT connected");
  } else {
    // Códigos frecuentes de state(): -2 no llega al broker (IP o firewall), -4 tiempo de espera agotado, 5 conexión no autorizada.
    Serial.printf("MQTT connect failed, state: %d\n", client_.state());
  }
}

/**
 * @brief Publica una lectura en el topic MQTT_TOPIC, en formato JSON.
 *
 * No hace nada si MQTT está desactivado o sin conexión: se descarta la lectura en
 * lugar de acumularla, porque la siguiente llega en pocos segundos.
 *
 * @param reading Lectura ya calibrada.
 */
void MqttPublisher::publish(const Reading& reading) {
  if (!enabled_ || !client_.connected()) return;

  char json[320];
  if (formatReadingJson(reading, json, sizeof(json)) == 0) return;
  client_.publish(config::MQTT_TOPIC, json);
}
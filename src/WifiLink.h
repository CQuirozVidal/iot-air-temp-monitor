#pragma once

#include <ESP8266WiFi.h>

#include "LinkState.h"

/**
 * @brief Conexión WiFi del dispositivo, con reconexión automática y estado consultable.
 *
 * No bloquea: begin() lanza la conexión y update() sigue su evolución en cada
 * vuelta del loop.
 */
class WifiLink {
 public:
  /**
   * @brief Registra los avisos del chip y arranca la conexión.
   *
   * Guarda punteros a los textos recibidos, no copias: deben seguir existiendo
   * mientras viva el objeto (por ejemplo, constantes o macros).
   *
   * @param ssid Nombre de la red WiFi (de 2.4 GHz).
   * @param password Contraseña de la red.
   * @param hostname Nombre del dispositivo en la red.
   */
  void begin(const char* ssid, const char* password, const char* hostname);

  void update();

  LinkState state() const { return state_; }

  /**
   * @brief Indica si el dispositivo se acaba de conectar.
   *
   * @return true una sola vez después de cada conexión; false las demás veces.
   */
  bool consumeConnected();

  /** @brief Dirección IP actual del dispositivo, como texto. */
  String ip() const { return WiFi.localIP().toString(); }

 private:
  /** @brief Apaga y enciende la radio y lanza una conexión nueva. */
  void restartRadio();

  const char* ssid_ = nullptr;      // Nombre de la red. 
  const char* password_ = nullptr;  // Contraseña de la red. 
  const char* hostname_ = nullptr;  // Nombre del dispositivo en la red. 

  // Avisos del chip (obtuvo IP, perdió la red). Deben vivir mientras exista el objeto: al destruirse se desregistran. 
  WiFiEventHandler onGotIp_;
  WiFiEventHandler onDisconnected_;

  bool connected_ = false;       // true mientras el chip tiene conexión; la actualizan los avisos. 
  bool connectedEvent_ = false;  // true desde que conecta hasta que se llama consumeConnected(). 

  LinkState state_ = LinkState::Connecting;  // Estado que se informa al resto del programa. 
  uint32_t attemptAt_ = 0;                   // Momento (millis) del último intento de conexión. 
};
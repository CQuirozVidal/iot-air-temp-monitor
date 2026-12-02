#pragma once

#include <ESP8266WebServer.h>

#include "Reading.h"

/**
 * @brief Servidor web local del dispositivo.
 *
 * Sirve la página del dashboard (data/index.html, guardada en LittleFS) y la
 * última lectura en /api como JSON. También anuncia el nombre del dispositivo
 * en la red por mDNS.
 */
class WebDashboard {
 public:
  WebDashboard();

  /**
   * @brief Monta LittleFS, registra las rutas, arranca el servidor y anuncia el nombre.
   *
   * @param hostname Nombre del dispositivo; el dashboard se abre como <hostname>.local.
   */
  void begin(const char* hostname);

  void update(); // Atiende las peticiones HTTP y mDNS; no bloquea.

  void setReading(const Reading& reading) { reading_ = reading; } // Guarda la última lectura para que /api la devuelva en JSON.

 private:
  void handleRoot(); // Responde la página principal (data/index.html) guardada en LittleFS. Si el archivo no existe, responde un error 500 con la instrucción para subirlo.

  void handleApi(); // Responde la última lectura en JSON. Si no hay lectura, devuelve un JSON con dhtOk = false.

  ESP8266WebServer server_;  // Servidor HTTP 80, que sirve la página y la API. 
  Reading reading_;          // Actualiza en cada loop() con la última lectura de sensores, para que /api la devuelva en JSON.
};
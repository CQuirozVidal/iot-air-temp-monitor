#include "WebDashboard.h"

#include <ESP8266mDNS.h>
#include <LittleFS.h>

#include "ReadingJson.h"

// El puerto 80 es el estándar de HTTP: permite abrir la dirección sin escribir el puerto.
WebDashboard::WebDashboard() : server_(80) {}

/**
 * @brief Monta el sistema de archivos, registra las rutas, arranca el servidor y anuncia el nombre.
 *
 * Rutas: "/" sirve la página guardada en LittleFS y "/api" devuelve la última lectura en JSON.
 * El nombre se anuncia por mDNS, así el dashboard se abre como <hostname>.local.
 *
 * @param hostname Nombre del dispositivo en la red local.
 */
void WebDashboard::begin(const char* hostname) {
  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed");
  }

  server_.on("/", [this]() { handleRoot(); });
  server_.on("/api", [this]() { handleApi(); });
  server_.begin();

  if (MDNS.begin(hostname)) {
    // Publica el servicio HTTP para que otros equipos lo descubran en la red.
    MDNS.addService("http", "tcp", 80);
  } else {
    Serial.println("mDNS failed to start");
  }
}

/**
 * @brief Atiende las peticiones HTTP pendientes y las consultas mDNS.
 *
 * Llamar en cada vuelta del loop. No bloquea: si no hay nada pendiente, vuelve enseguida.
 */
void WebDashboard::update() {
  server_.handleClient();
  MDNS.update();
}

/**
 * @brief Responde la página principal (data/index.html) guardada en LittleFS.
 *
 * Si el archivo no existe, responde un error 500 con la instrucción para subirlo.
 */
void WebDashboard::handleRoot() {
  File file = LittleFS.open("/index.html", "r");
  if (!file) {
    server_.send(500, "text/plain", "index.html not found in LittleFS. Run 'Upload Filesystem Image'.");
    return;
  }

  // streamFile envía el archivo por partes, sin cargarlo completo en RAM (el ESP8266 tiene poca).
  server_.streamFile(file, "text/html");
  file.close();
}

/**
 * @brief Responde la última lectura en formato JSON.
 *
 * La página la consulta periódicamente para actualizar los valores.
 */
void WebDashboard::handleApi() {
  char json[320];
  formatReadingJson(reading_, json, sizeof(json));
  server_.send(200, "application/json", json);
}
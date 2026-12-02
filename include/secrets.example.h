#pragma once

/**
 * Plantilla de credenciales. Copiar este archivo como secrets.h y completar los valores.
 * secrets.h está en .gitignore: nunca se sube al repositorio.
 */

#define WIFI_SSID "your-ssid" // Nombre de la red WiFi. Debe ser de 2.4 GHz: el ESP8266 no ve redes de 5 GHz. 

#define WIFI_PASSWORD "your-password" // Contraseña de la red WiFi. 

#define MQTT_HOST "192.168.1.100" // IP o nombre del equipo que ejecuta el broker MQTT. Vacío ("") desactiva MQTT. 

#pragma once

/**
 * @brief Estados de conexión del dispositivo. Cada uno se muestra con un color en el LED.
 */
enum class LinkState {
  NoSignal,    // Sin red WiFi (rojo). 
  Connecting,  // Intentando conectar (azul parpadeando). 
  Local,       // Conectado a la red local (azul fijo). 
  Aws          // Conectado a la nube (verde). Aún no se usa. 
};
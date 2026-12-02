#pragma once

#include <Arduino.h>

namespace config {

/**
 * @name Sensores
 * D3 y D4 se evitan para el DHT22: son pines de arranque con pull-up en la placa.
 */
constexpr uint8_t DHT_PIN = D5;    // Pin de datos del DHT22. 
constexpr uint8_t MQ135_PIN = A0;  // Entrada analógica del MQ135. 


/**
 * @name LED RGB
 * LED KY-016 de cátodo común: HIGH enciende cada color.
 */
constexpr uint8_t LED_RED_PIN = D0;
constexpr uint8_t LED_GREEN_PIN = D6;
constexpr uint8_t LED_BLUE_PIN = D7;


/**
 * @name Pantalla OLED
 * SSD1306 por I2C (SDA = D2, SCL = D1).
 */
constexpr uint8_t OLED_WIDTH = 128;      // Ancho en píxeles. 
constexpr uint8_t OLED_HEIGHT = 32;      // Alto en píxeles. 
constexpr uint8_t OLED_ADDRESS = 0x3C;   // Dirección I2C de la pantalla. 


/**
 * @brief Nombre del dispositivo en la red local.
 *
 * Con mDNS el dashboard se abre como http://monitor-ambiente.local
 */
constexpr const char* HOSTNAME = "monitor-ambiente";

/**
 * @name MQTT
 * La dirección del broker (MQTT_HOST) no está aquí: se define en secrets.h.
 * El dashboard debe suscribirse al mismo topic que usa el dispositivo para publicar.
 */
constexpr uint16_t MQTT_PORT = 1883;                             // Puerto MQTT estándar. 
constexpr const char* MQTT_TOPIC = "monitor-ambiente/lecturas";  // Topic donde se publica cada lectura. 
constexpr uint32_t MQTT_RETRY_MS = 5000;                         // Espera entre intentos de conexión. 

/**
 * @name Calibración del DHT22
 * Cada offset se calcula como valor de referencia menos valor medido,
 * contra un medidor de referencia.
 */
constexpr float TEMP_OFFSET = 1.5f;        // En grados Celsius. 
constexpr float HUMIDITY_OFFSET = -18.0f;  // En puntos porcentuales. 

/**
 * @name MQ135: conversión a CO2 estimado
 * Curva del datasheet: ppm = A * (Rs/R0)^B.
 *
 * El divisor externo 10k/20k queda en paralelo con el interno de la placa (220k + 100k): por eso el factor es 1.53 y no 1.5.
 * RL es la resistencia de carga del módulo; la marcada "102" vale 1 kΩ.
 */
constexpr float ADC_MAX_VOLTS = 3.3f;           // Voltaje máximo que mide el ADC. 
constexpr float MQ135_DIVIDER_RATIO = 1.53f;    // Factor que deshace el divisor de voltaje. 
constexpr float MQ135_SUPPLY_VOLTS = 5.0f;      // Alimentación del módulo. 
constexpr float MQ135_RL_KOHM = 1.0f;           // Resistencia de carga, en kΩ. 
constexpr float MQ135_CURVE_A = 116.6020682f;   // Constante A de la curva. 
constexpr float MQ135_CURVE_B = -2.769034857f;  // Exponente B de la curva. 
constexpr float CLEAN_AIR_PPM = 420.0f;         // CO2 del aire exterior limpio, para fijar R0. 

/**
 * @name Calidad de la habitación
 * Buena / Regular / Mala, con rangos de confort interior habituales.
 * Cada variable tiene un rango "bueno" y otro "regular" más amplio; fuera de ambos es "mala".
 */
constexpr float CO2_GOOD_MAX = 800.0f;   // CO2 en ppm: hasta aquí es buena. 
constexpr float CO2_FAIR_MAX = 1200.0f;  // CO2 en ppm: hasta aquí es regular. 

constexpr float TEMP_GOOD_MIN = 20.0f;   // Temperatura en °C. 
constexpr float TEMP_GOOD_MAX = 26.0f;
constexpr float TEMP_FAIR_MIN = 18.0f;
constexpr float TEMP_FAIR_MAX = 28.0f;

constexpr float HUM_GOOD_MIN = 40.0f;    // Humedad relativa en %. 
constexpr float HUM_GOOD_MAX = 60.0f;
constexpr float HUM_FAIR_MIN = 30.0f;
constexpr float HUM_FAIR_MAX = 70.0f;

/**
 * @name Tiempos
 * Todos en milisegundos.
 */
constexpr uint32_t READ_INTERVAL_MS = 2000;    // Entre lecturas; el DHT22 no admite más rápido. 
constexpr uint32_t WIFI_TIMEOUT_MS = 15000;    // Sin conectar antes de marcar "sin señal". 
constexpr uint32_t WIFI_RETRY_MS = 30000;      // Espera en "sin señal" antes de reintentar. 
constexpr uint32_t BLINK_INTERVAL_MS = 300;    // Medio período del parpadeo del LED. 
constexpr uint32_t ADDRESS_SCREEN_MS = 5000;   // Cuánto se muestra la dirección al conectar. 

}  // namespace config
#pragma once

#include <Arduino.h>

namespace config {

// D3 y D4 se evitan para el DHT22: son pines de arranque con pull-up en la placa.
constexpr uint8_t DHT_PIN = D5;
constexpr uint8_t MQ135_PIN = A0;

// LED RGB KY-016, cátodo común (HIGH enciende).
constexpr uint8_t LED_RED_PIN = D0;
constexpr uint8_t LED_GREEN_PIN = D6;
constexpr uint8_t LED_BLUE_PIN = D7;

// OLED SSD1306 por I2C (SDA = D2, SCL = D1).
constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 32;
constexpr uint8_t OLED_ADDRESS = 0x3C;

// Accesible en la red local como http://monitor-aire.local
constexpr const char* HOSTNAME = "monitor-aire";

// Calibración del DHT22: valor de referencia - valor medido.
constexpr float TEMP_OFFSET = 1.5f;
constexpr float HUMIDITY_OFFSET = -18.0f;

// MQ135 -> CO2 estimado.
// El divisor externo 10k/20k queda en paralelo con el interno de la placa (220k+100k): factor 1.53.
// RL es la resistencia de carga del módulo (SMD "102" = 1 kΩ).
// Curva del datasheet: ppm = A * (Rs/R0)^B.
constexpr float ADC_MAX_VOLTS = 3.3f;
constexpr float MQ135_DIVIDER_RATIO = 1.53f;
constexpr float MQ135_SUPPLY_VOLTS = 5.0f;
constexpr float MQ135_RL_KOHM = 1.0f;
constexpr float MQ135_CURVE_A = 116.6020682f;
constexpr float MQ135_CURVE_B = -2.769034857f;
constexpr float CLEAN_AIR_PPM = 420.0f;

// Calidad de la habitación: Buena / Regular / Mala (rangos de confort interior habituales).
constexpr float CO2_GOOD_MAX = 800.0f;
constexpr float CO2_FAIR_MAX = 1200.0f;

constexpr float TEMP_GOOD_MIN = 20.0f;
constexpr float TEMP_GOOD_MAX = 26.0f;
constexpr float TEMP_FAIR_MIN = 18.0f;
constexpr float TEMP_FAIR_MAX = 28.0f;

constexpr float HUM_GOOD_MIN = 40.0f;
constexpr float HUM_GOOD_MAX = 60.0f;
constexpr float HUM_FAIR_MIN = 30.0f;
constexpr float HUM_FAIR_MAX = 70.0f;

// Tiempos, en milisegundos.
constexpr uint32_t READ_INTERVAL_MS = 2000;  // El DHT22 no admite lecturas más rápidas.
constexpr uint32_t WIFI_TIMEOUT_MS = 15000;
constexpr uint32_t WIFI_RETRY_MS = 30000;
constexpr uint32_t BLINK_INTERVAL_MS = 300;
constexpr uint32_t ADDRESS_SCREEN_MS = 5000;

}  // namespace config
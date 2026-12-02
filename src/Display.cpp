#include "Display.h"
#include "config.h"


// El -1 indica que la pantalla no tiene un pin de reset dedicado.
Display::Display() : oled_(config::OLED_WIDTH, config::OLED_HEIGHT, &Wire, -1) {}

/**
 * @brief Inicializa la pantalla y configura el estilo de texto.
 *
 * SSD1306_SWITCHCAPVCC hace que el controlador genere internamente el voltaje
 * de la pantalla a partir de la alimentación de 3.3 V.
 *
 * @return false si la pantalla no responde en el bus I2C.
 */
bool Display::begin() {
  if (!oled_.begin(SSD1306_SWITCHCAPVCC, config::OLED_ADDRESS)) return false;
  oled_.setTextSize(1);
  oled_.setTextColor(SSD1306_WHITE);
  return true;
}

void Display::showMessage(const char* text) {
  oled_.clearDisplay();
  oled_.setCursor(0, 0);
  oled_.println(text);
  oled_.display();
}

/**
 * @brief Muestra la dirección de acceso al dashboard web.
 *
 * Registra cuándo se mostró, para que showReadings() no la reemplace
 * antes de ADDRESS_SCREEN_MS.
 *
 * @param hostname Nombre del dispositivo en la red local; la pantalla lo muestra como <hostname>.local (mDNS: acceso por nombre en vez de por número).
 * @param ip Dirección IP del dispositivo. Se muestra de respaldo, porque no todos los sistemas resuelven nombres .local.
 */
void Display::showAddress(const char* hostname, const String& ip) {
  oled_.clearDisplay();
  oled_.setCursor(0, 0);
  oled_.println("WiFi conectado");
  oled_.println("Abrir en el celular:");
  oled_.printf("%s.local\n", hostname);
  oled_.println(ip);
  oled_.display();

  addressShownAt_ = millis();
  showingAddress_ = true;
}

/**
 * @brief Dibuja la última lectura: temperatura, humedad, CO2 y estado de la habitación.
 *
 * Con texto de tamaño 1 cada línea mide 8 px, así que en una pantalla de 32 px
 * de alto caben 4 líneas. No hace nada mientras se muestra la pantalla de dirección.
 *
 * @param reading Lectura ya calibrada.
 */
void Display::showReadings(const Reading& reading) {
  if (showingAddress_ && millis() - addressShownAt_ < config::ADDRESS_SCREEN_MS) return;
  showingAddress_ = false;

  oled_.clearDisplay();
  oled_.setCursor(0, 0);

  if (reading.dhtOk) {
    oled_.printf("Temp: %.1f C\n", reading.temperature);
    oled_.printf("Hum:  %.1f %%\n", reading.humidity);
  } else {
    oled_.println("DHT22 error");
    oled_.println();
  }
  oled_.printf("CO2: ~%.0f ppm\n", reading.co2);
  oled_.printf("Hab.: %s", qualityLabel(reading.room));
  oled_.display();
}

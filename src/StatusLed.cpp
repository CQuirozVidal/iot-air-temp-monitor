#include "StatusLed.h"

#include <Arduino.h>

#include "config.h"


void StatusLed::begin() {
  pinMode(config::LED_RED_PIN, OUTPUT);
  pinMode(config::LED_GREEN_PIN, OUTPUT);
  pinMode(config::LED_BLUE_PIN, OUTPUT);
  show(Color::Off);
}

void StatusLed::setState(LinkState state) {
  state_ = state;
}

/**
 * @brief Aplica al LED el color que corresponde al estado actual.
 *
 * Rojo: sin señal. Azul parpadeando: conectando. Azul fijo: conectado a la red local.
 * Verde: conectado a la nube.
 *
 * Se llama en cada vuelta del loop, porque el parpadeo se calcula con el reloj
 * en lugar de usar delay(), que bloquearía el resto del programa.
 */
void StatusLed::update() {
  switch (state_) {
    case LinkState::NoSignal:
      show(Color::Red);
      break;
    case LinkState::Connecting: {
      // Divide el tiempo en tramos de BLINK_INTERVAL_MS: tramos pares encienden, impares apagan.
      bool on = (millis() / config::BLINK_INTERVAL_MS) % 2 == 0;
      show(on ? Color::Blue : Color::Off);
      break;
    }
    case LinkState::Local:
      show(Color::Blue);
      break;
    case LinkState::Aws:
      show(Color::Green);
      break;
  }
}

/**
 * @brief Enciende un solo color del LED y apaga los otros dos.
 *
 * El LED es de cátodo común, por eso HIGH enciende cada color.
 *
 * @param color Color a mostrar, o Color::Off para apagarlo.
 */
void StatusLed::show(Color color) {
  digitalWrite(config::LED_RED_PIN, color == Color::Red ? HIGH : LOW);
  digitalWrite(config::LED_GREEN_PIN, color == Color::Green ? HIGH : LOW);
  digitalWrite(config::LED_BLUE_PIN, color == Color::Blue ? HIGH : LOW);
}
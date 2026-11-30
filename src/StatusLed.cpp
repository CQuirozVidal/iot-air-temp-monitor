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

void StatusLed::update() {
  switch (state_) {
    case LinkState::NoSignal:
      show(Color::Red);
      break;
    case LinkState::Connecting: {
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

void StatusLed::show(Color color) {
  digitalWrite(config::LED_RED_PIN, color == Color::Red ? HIGH : LOW);
  digitalWrite(config::LED_GREEN_PIN, color == Color::Green ? HIGH : LOW);
  digitalWrite(config::LED_BLUE_PIN, color == Color::Blue ? HIGH : LOW);
}

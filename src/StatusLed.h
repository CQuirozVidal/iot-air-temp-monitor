#pragma once

#include "LinkState.h"

/**
 * @brief LED RGB que indica con un color el estado de la conexión.
 */
class StatusLed {
 public:
 
  void begin();

  void setState(LinkState state);

  /**
   * @brief Aplica el color del estado actual.
   *
   * Llamar en cada vuelta del loop para que el parpadeo sea fluido.
   */
  void update();

 private:
  enum class Color { Off, Red, Green, Blue }; // Color::Red = rojo, Color::Green = verde, Color::Blue = azul.

  void show(Color color); // Enciende un solo color del LED y apaga los otros dos. El LED es de cátodo común, por eso HIGH enciende cada color.

  LinkState state_ = LinkState::Connecting; // Estado de la conexión, que determina el color del LED.
};
#pragma once

#include "LinkState.h"

class StatusLed {
 public:
  void begin();
  void setState(LinkState state);

  // Llamar en cada vuelta del loop para que el parpadeo sea fluido.
  void update();

 private:
  enum class Color { Off, Red, Green, Blue };

  void show(Color color);

  LinkState state_ = LinkState::Connecting;
};

#pragma once

#include "raylib.h"
#include "weft/types.hpp"

using namespace weft;

namespace input {
enum class Key {
  A,
  B,
  C,
  D,
  E,
  F,
  G,
  H,
  I,
  J,
  K,
  L,
  M,
  N,
  O,
  P,
  Q,
  R,
  S,
  T,
  U,
  V,
  W,
  X,
  Y,
  Z,
  Num0,
  Num1,
  Num2,
  Num3,
  Num4,
  Num5,
  Num6,
  Num7,
  Num8,
  Num9,
  Space,
  Enter,
  Escape,
  Tab,
  Backspace,
  Left,
  Right,
  Up,
  Down,
  LeftShift,
  RightShift,
  Ctrl,
  F1,
  F2,
  F3,
  F4,
  F5,
  F6,
  F7,
  F8,
  F9,
  F10,
  F11,
  F12
};

enum class MouseButton { Left, Middle, Right };

int key_to_raylib(Key k);
int mouse_to_raylib(MouseButton b);

class Input {
public:
  static bool is_key_down(Key k);
  static bool is_key_pressed(Key k);
  static bool is_key_released(Key k);

  static bool is_mouse_down(MouseButton b);
  static bool is_mouse_pressed(MouseButton b);
  static bool is_mouse_released(MouseButton b);
  static Vec2 mouse_position();
  static Vec2 mouse_delta();
  static float wheel_delta();
};

} // namespace input

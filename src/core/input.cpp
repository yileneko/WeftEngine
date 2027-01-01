#include "weft/input.hpp"
#include "../assist/tools.hpp"
#include "raylib.h"
#include "weft/types.hpp"

using namespace weft;
using namespace assist;

namespace input {
int key_to_raylib(Key k) {
  switch (k) {
  case Key::A:
    return KEY_A;
  case Key::B:
    return KEY_B;
  case Key::C:
    return KEY_C;
  case Key::D:
    return KEY_D;
  case Key::E:
    return KEY_E;
  case Key::F:
    return KEY_F;
  case Key::G:
    return KEY_G;
  case Key::H:
    return KEY_H;
  case Key::I:
    return KEY_I;
  case Key::J:
    return KEY_J;
  case Key::K:
    return KEY_K;
  case Key::L:
    return KEY_L;
  case Key::M:
    return KEY_M;
  case Key::N:
    return KEY_N;
  case Key::O:
    return KEY_O;
  case Key::P:
    return KEY_P;
  case Key::Q:
    return KEY_Q;
  case Key::R:
    return KEY_R;
  case Key::S:
    return KEY_S;
  case Key::T:
    return KEY_T;
  case Key::U:
    return KEY_U;
  case Key::V:
    return KEY_V;
  case Key::W:
    return KEY_W;
  case Key::X:
    return KEY_X;
  case Key::Y:
    return KEY_Y;
  case Key::Z:
    return KEY_Z;

  case Key::Num0:
    return KEY_ZERO;
  case Key::Num1:
    return KEY_ONE;
  case Key::Num2:
    return KEY_TWO;
  case Key::Num3:
    return KEY_THREE;
  case Key::Num4:
    return KEY_FOUR;
  case Key::Num5:
    return KEY_FIVE;
  case Key::Num6:
    return KEY_SIX;
  case Key::Num7:
    return KEY_SEVEN;
  case Key::Num8:
    return KEY_EIGHT;
  case Key::Num9:
    return KEY_NINE;

  case Key::Space:
    return KEY_SPACE;
  case Key::Enter:
    return KEY_ENTER;
  case Key::Escape:
    return KEY_ESCAPE;
  case Key::Tab:
    return KEY_TAB;
  case Key::Backspace:
    return KEY_BACKSPACE;

  case Key::Left:
    return KEY_LEFT;
  case Key::Right:
    return KEY_RIGHT;
  case Key::Up:
    return KEY_UP;
  case Key::Down:
    return KEY_DOWN;

  case Key::LeftShift:
    return KEY_LEFT_SHIFT;
  case Key::RightShift:
    return KEY_RIGHT_SHIFT;
  case Key::Ctrl:
    return KEY_LEFT_CONTROL; // 见下方说明

  case Key::F1:
    return KEY_F1;
  case Key::F2:
    return KEY_F2;
  case Key::F3:
    return KEY_F3;
  case Key::F4:
    return KEY_F4;
  case Key::F5:
    return KEY_F5;
  case Key::F6:
    return KEY_F6;
  case Key::F7:
    return KEY_F7;
  case Key::F8:
    return KEY_F8;
  case Key::F9:
    return KEY_F9;
  case Key::F10:
    return KEY_F10;
  case Key::F11:
    return KEY_F11;
  case Key::F12:
    return KEY_F12;
  }
  return KEY_NULL;
}

int mouse_to_raylib(MouseButton b) {
  switch (b) {
  case MouseButton::Left:
    return MOUSE_BUTTON_LEFT;
  case MouseButton::Middle:
    return MOUSE_BUTTON_MIDDLE;
  case MouseButton::Right:
    return MOUSE_BUTTON_RIGHT;
  }
  return KEY_NULL;
}

bool Input::is_key_down(Key k) { return IsKeyDown(key_to_raylib(k)); }
bool Input::is_key_pressed(Key k) { return IsKeyPressed(key_to_raylib(k)); }
bool Input::is_key_released(Key k) { return IsKeyReleased(key_to_raylib(k)); }

bool Input::is_mouse_down(MouseButton b) {
  return IsMouseButtonDown(mouse_to_raylib(b));
}
bool Input::is_mouse_pressed(MouseButton b) {
  return IsMouseButtonPressed(mouse_to_raylib(b));
}
bool Input::is_mouse_released(MouseButton b) {
  return IsMouseButtonReleased(mouse_to_raylib(b));
}

Vec2 Input::mouse_position() { return from_rlvec(GetMousePosition()); }
Vec2 Input::mouse_delta() { return from_rlvec(GetMouseDelta()); }
float Input::wheel_delta() { return GetMouseWheelMove(); }
} // namespace input

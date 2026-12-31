#pragma once
#include <cstdint>
#include <math.h>

using namespace std;

namespace weft {
struct Vec2 {
  float x = 0.0f, y = 0.0f;

  Vec2() = default;
  Vec2(float x, float y) : x(x), y(y) {};

  Vec2 operator+(Vec2 o) const { return {x + o.x, y + o.y}; };
  Vec2 operator-(Vec2 o) const { return {x - o.x, y - o.y}; };
  Vec2 operator*(Vec2 o) const { return {x * o.x, y * o.y}; };
  Vec2 &operator+=(Vec2 o) {
    x += o.x;
    y += o.y;
    return *this;
  };
  Vec2 &operator-=(Vec2 o) {
    x -= o.x;
    y -= o.x;
    return *this;
  }
  Vec2 &operator*=(float s) {
    x *= s;
    y *= s;
    return *this;
  }

  float length() { return sqrt(x * x + y * y); }
};

struct Rect {
  float x = 0, y = 0, w = 0, h = 0;
};
} // namespace weft

#pragma once

#include <cstdint>

namespace render {
struct Color {
  uint8_t r = 0, g = 0, b = 0, a = 255;
};

inline Color WEFT_WHITE = {255, 255, 255, 255};
inline Color WEFT_BLACK = {0, 0, 0, 255};

void clear_background(Color c);
} // namespace render

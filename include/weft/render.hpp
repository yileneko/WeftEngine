#pragma once

#include "camera.hpp"
#include "types.hpp"
#include <cstdint>

using namespace weft;

namespace render {
struct Color {
  uint8_t r = 0, g = 0, b = 0, a = 255;
};

inline const Color WEFT_WHITE = {255, 255, 255, 255};
inline const Color WEFT_BLACK = {0, 0, 0, 255};
inline const Color WEFT_BLUE = {0, 0, 255, 255};
inline const Color WEFT_RED = {255, 0, 0, 255};
inline const Color WEFT_GREEN = {0, 255, 0, 255};
inline const Color WEFT_YELLOW = {255, 255, 0, 255};

void begin_camera(const camera::Camera &cam);
void end_camera();

void clear_background(Color c);
void draw_rect(Rect r, Color c);
void draw_rect_lines(Rect r, float thick, Color c);
void draw_circle(Vec2 center, float radius, Color c);
void draw_text(const char *text, Vec2 pos, int size, Color c);
} // namespace render

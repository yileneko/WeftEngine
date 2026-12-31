#include "weft/render.hpp"
#include "raylib.h"
#include "weft/types.hpp"

namespace render {
::Color to_rlcolor(render::Color c) { return ::Color{c.r, c.g, c.b, c.a}; }
Rectangle to_rlrect(Rect r) { return Rectangle{r.x, r.y, r.w, r.h}; };

void clear_background(render::Color c) { ClearBackground(to_rlcolor(c)); }

void draw_rect(Rect r, render::Color c) {
  DrawRectangleRec(to_rlrect(r), to_rlcolor(c));
}
void draw_rect_lines(Rect r, float thick, Color c) {
  DrawRectangleLinesEx(to_rlrect(r), thick, to_rlcolor(c));
}
void draw_circle(Vec2 center, float radius, Color c) {
  DrawCircle(center.x, center.y, radius, to_rlcolor(c));
}
void draw_text(const char *text, Vec2 pos, int size, Color c) {
  DrawText(text, pos.x, pos.y, size, to_rlcolor(c));
}
} // namespace render

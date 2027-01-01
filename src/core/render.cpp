#include "weft/render.hpp"
#include "../assist/tools.hpp"
#include "raylib.h"
#include "weft/camera.hpp"
#include "weft/types.hpp"

using namespace assist;

namespace render {
void begin_camera(const camera::Camera &cam) {
  ::Camera2D rl{};
  rl.offset = to_rlvec(cam.offset());
  rl.rotation = cam.rotation;
  rl.target = to_rlvec(cam.target);
  rl.zoom = cam.zoom;
  BeginMode2D(rl);
}
void end_camera() { EndMode2D(); }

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

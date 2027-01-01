#include "assist/tools.hpp"
#include "raylib.h"
#include "weft/render.hpp"
#include "weft/types.hpp"

using namespace weft;

namespace assist {
Vec2 from_rlvec(Vector2 vector2) {
  Vec2 ret(vector2.x, vector2.y);
  return ret;
}
::Vector2 to_rlvec(Vec2 vec2) { return {vec2.x, vec2.y}; }
::Color to_rlcolor(render::Color c) { return ::Color{c.r, c.g, c.b, c.a}; }
Rectangle to_rlrect(Rect r) { return Rectangle{r.x, r.y, r.w, r.h}; };
} // namespace assist

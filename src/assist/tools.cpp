#include "raylib.h"
#include "weft/types.hpp"

using namespace weft;

namespace assist {
Vec2 vector2_to_vec2(Vector2 vector2) {
  Vec2 ret(vector2.x, vector2.y);
  return ret;
}
} // namespace assist

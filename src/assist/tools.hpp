#pragma once

#include "raylib.h"
#include "weft/render.hpp"
#include "weft/types.hpp"

using namespace weft;

namespace assist {
Vec2 from_rlvec(Vector2 vector2);
::Vector2 to_rlvec(Vec2 vec2);
::Color to_rlcolor(render::Color c);
Rectangle to_rlrect(Rect r);
} // namespace assist

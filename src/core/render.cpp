#include "weft/render.hpp"
#include "raylib.h"

namespace render {
::Color to_rl(render::Color c) { return ::Color{c.r, c.g, c.b, c.a}; }

void clear_background(render::Color c) { ClearBackground(to_rl(c)); }
} // namespace render

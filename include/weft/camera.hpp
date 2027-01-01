#pragma once

#include "types.hpp"

using namespace weft;

namespace camera {
struct Camera {
  Vec2 target{0.0f, 0.0f};
  Vec2 viewport{100.0f, 100.0f};
  float zoom = 1.0f;
  float rotation = 0.0f;

  Vec2 offset() const { return Vec2{viewport.x * 0.5f, viewport.y * 0.5f}; };

  Vec2 world_to_screen(Vec2 w) const {
    Vec2 rel = (w - target) * zoom;
    if (rotation != 0.0f) {
      const float rad = -rotation * 0.017453292519943295f;
      const float c = std::cos(rad), s = std::sin(rad);
      rel = {rel.x * c - rel.y * s, rel.x * s + rel.y * c};
    }
    return rel + offset();
  }
  Vec2 screen_to_world(Vec2 s, float z) const {
    Vec2 rel = s - offset();
    if (rotation != 0.0f) {
      const float rad = rotation * 0.017453292519943295f;
      const float c = std::cos(rad), s = std::sin(rad);
      rel = {rel.x * c - rel.y * s, rel.x * s + rel.y * c};
    }
    return rel * (1.0f / z) + target;
  }
  Vec2 screen_to_world(Vec2 s) const {
    Vec2 rel = s - offset();
    if (rotation != 0.0f) {
      const float rad = rotation * 0.017453292519943295f;
      const float c = std::cos(rad), s = std::sin(rad);
      rel = {rel.x * c - rel.y * s, rel.x * s + rel.y * c};
    }
    return rel * (1.0f / zoom) + target;
  }

  Rect visible_rect() const {
    const Vec2 tl = screen_to_world({0.0f, 0.0f});
    const Vec2 br = screen_to_world(viewport);
    return {tl.x, tl.y, br.x - tl.x, br.y - tl.y};
  }

  Vec2 look_at(Vec2 world_pt) { return world_pt; }

  Vec2 zoom_at(Vec2 screen_pt, float z) {
    const Vec2 before = screen_to_world(screen_pt);
    const Vec2 after = screen_to_world(screen_pt, z);
    return before - after;
  }
};
} // namespace camera

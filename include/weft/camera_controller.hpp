#pragma once

#include "camera.hpp"
#include "types.hpp"
#include <math.h>

namespace camera {
class FollowController {
public:
  FollowController() {};
  FollowController(float stiffness) : stiffness_(stiffness) {};

  void update(Camera &cam, Vec2 target, float dt) {
    float t = 1.0f - std::exp(-stiffness_ * dt);
    current_.x += (target.x - cam.target.x) * t;
    current_.y += (target.y - cam.target.y) * t;
    cam.target = current_;
  }

  void nudge(Vec2 delta) {
    current_.x += delta.x;
    current_.y += delta.y;
  }

  void snap_to(Camera &cam, Vec2 pos) {
    current_ = pos;
    cam.target = pos;
  }

  float get_stiffness() { return stiffness_; }
  void set_stiffness(float stiffness) { stiffness_ = stiffness; }

private:
  Vec2 current_ = {0.0f, 0.0f};
  float stiffness_ = 8.0f;
};
} // namespace camera

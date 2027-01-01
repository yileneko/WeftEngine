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
    cam.target.x += (target.x - cam.target.x) * t;
    cam.target.y += (target.y - cam.target.y) * t;
  }

  float get_stiffness() { return stiffness_; }
  void set_stiffness(float stiffness) { stiffness_ = stiffness; }

private:
  float stiffness_ = 8.0f;
};
} // namespace camera

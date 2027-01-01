#include "weft/application.hpp"
#include "weft/camera.hpp"
#include "weft/camera_controller.hpp"
#include "weft/input.hpp"
#include "weft/render.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace application;
using namespace input;

class FollowTest : public Application {
public:
  FollowTest() = default;

protected:
  void on_update(double dt) override {
    const float fdt = static_cast<float>(dt);
    if (fdt > 1e-6f)
      fps_ = 1.0f / fdt;

    if (Input::is_key_released(Key::Q)) {
      kill();
      return;
    }

    if (Input::is_key_released(Key::T))
      auto_orbit_ = !auto_orbit_;

    if (auto_orbit_) {
      orbit_t_ += fdt;
      constexpr float kR = 380.0f;
      pos_.x = std::cos(orbit_t_ * 1.5f) * kR;
      pos_.y = std::sin(orbit_t_ * 1.5f) * kR;
    } else {
      float dx = 0.0f, dy = 0.0f;
      if (Input::is_key_down(Key::A))
        dx -= 1.0f;
      if (Input::is_key_down(Key::D))
        dx += 1.0f;
      if (Input::is_key_down(Key::W))
        dy -= 1.0f;
      if (Input::is_key_down(Key::S))
        dy += 1.0f;
      const float len2 = dx * dx + dy * dy;
      if (len2 > 1e-6f) {
        const float inv = 1.0f / std::sqrt(len2);
        pos_.x += dx * inv * speed_ * fdt;
        pos_.y += dy * inv * speed_ * fdt;
      }
    }

    if (Input::is_key_released(Key::Z))
      follow_.set_stiffness(2.0f);
    if (Input::is_key_released(Key::X))
      follow_.set_stiffness(8.0f);
    if (Input::is_key_released(Key::C))
      follow_.set_stiffness(24.0f);

    if (Input::is_key_released(Key::Space))
      smooth_ = !smooth_;
    if (Input::is_key_released(Key::B))
      protect_zoom_ = !protect_zoom_;

    cam_.viewport =
        Vec2{static_cast<float>(get_width()), static_cast<float>(get_height())};

    bool zoomed = false;
    const float wheel = Input::wheel_delta();
    if (wheel != 0.0f) {
      const float nz =
          std::clamp(cam_.zoom * std::pow(1.06f, wheel), 0.25f, 4.0f);
      cam_.zoom_at(Input::mouse_position(), nz);
      zoomed = true;
    }

    if (smooth_) {
      if (!(protect_zoom_ && zoomed)) {
        follow_.update(cam_, pos_, fdt);
      }
    } else {
      cam_.look_at(pos_);
    }

    const Vec2 d{pos_.x - cam_.target.x, pos_.y - cam_.target.y};
    lag_ = std::sqrt(d.x * d.x + d.y * d.y);

    if (Input::is_key_released(Key::R)) {
      cam_.look_at(pos_);
      cam_.zoom = 1.0f;
    }
  }

  void on_draw() override {
    clear_background(render::WEFT_WHITE);
    render::begin_camera(cam_);

    draw_grid();

    const Rect box{pos_.x - size_ * 0.5f, pos_.y - size_ * 0.5f, size_, size_};
    draw_rect(box, render::WEFT_BLUE);
    draw_rect_lines(box, 2.0f, render::WEFT_BLACK);

    draw_circle(cam_.target, 16.0f, render::WEFT_RED);

    const Vec2 mw = cam_.screen_to_world(Input::mouse_position());
    draw_circle(mw, 5.0f, render::WEFT_GREEN);

    render::end_camera();

    char l1[128], l2[128], l3[128], l4[160];
    std::snprintf(l1, sizeof(l1), "player %7.1f %7.1f", pos_.x, pos_.y);
    std::snprintf(l2, sizeof(l2), "camera %7.1f %7.1f", cam_.target.x,
                  cam_.target.y);
    std::snprintf(l3, sizeof(l3), "lag %6.1f px   zoom %.2f   %.0f fps", lag_,
                  cam_.zoom, fps_);
    std::snprintf(l4, sizeof(l4), "%s   stiffness %.1f   zoom-protect %s",
                  smooth_ ? "SMOOTH" : "LOCKED", follow_.get_stiffness(),
                  protect_zoom_ ? "ON" : "OFF");

    draw_text(l1, {12, 12}, 18, render::WEFT_GREEN);
    draw_text(l2, {12, 36}, 18, render::WEFT_GREEN);
    draw_text(l3, {12, 60}, 18, render::WEFT_GREEN);
    draw_text(l4, {12, 88}, 18, render::WEFT_GREEN);

    draw_text("WASD move  T orbit  Z/X/C stiff  Space smooth  "
              "B zoom-protect  R reset  Q quit",
              {12, static_cast<float>(get_height()) - 28}, 15,
              render::WEFT_BLACK);
  }

private:
  void draw_grid() {
    constexpr float kStep = 64.0f;
    const Rect vis = cam_.visible_rect();
    const float gx0 = std::floor(vis.x / kStep) * kStep;
    const float gy0 = std::floor(vis.y / kStep) * kStep;
    for (float gx = gx0; gx <= vis.x + vis.w; gx += kStep)
      for (float gy = gy0; gy <= vis.y + vis.h; gy += kStep)
        draw_rect_lines(Rect{gx, gy, kStep, kStep}, 1.0f, render::WEFT_BLACK);
  }

  void draw_cross(Vec2 c, float half, float thick, render::Color col) {
    draw_rect(Rect{c.x - half, c.y - thick * 0.5f, half * 2.0f, thick}, col);
    draw_rect(Rect{c.x - thick * 0.5f, c.y - half, thick, half * 2.0f}, col);
  }

  Vec2 pos_{0.0f, 0.0f};
  float speed_ = 320.0f;
  float size_ = 44.0f;
  float lag_ = 0.0f;
  float fps_ = 0.0f;
  float orbit_t_ = 0.0f;
  bool auto_orbit_ = false;
  bool smooth_ = true;
  bool protect_zoom_ = true;

  camera::Camera cam_{};
  camera::FollowController follow_{8.0f};
};

int main() {
  FollowTest app;
  app.init(960, 640, "follow controller test", 144);
  app.run();
  return 0;
}

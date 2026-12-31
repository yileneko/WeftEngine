#include "weft/application.hpp"
#include "weft/input.hpp"
#include "weft/render.hpp"

#include <cmath>
#include <cstdio>

using namespace application;
using namespace input;
using namespace weft;
using namespace render;

class MoveBox : public Application {
public:
  MoveBox() = default;

protected:
  void on_update(double dt) override {
    if (Input::is_key_released(Key::Q)) {
      kill();
      return;
    }

    Vec2 dir{0.0f, 0.0f};
    if (Input::is_key_down(Key::A))
      dir.x -= 1.0f;
    if (Input::is_key_down(Key::D))
      dir.x += 1.0f;
    if (Input::is_key_down(Key::W))
      dir.y -= 1.0f;
    if (Input::is_key_down(Key::S))
      dir.y += 1.0f;

    const float len2 = dir.x * dir.x + dir.y * dir.y;
    if (len2 > 1e-6f) {
      const float inv = 1.0f / std::sqrt(len2);
      dir.x *= inv;
      dir.y *= inv;
      pos_ += dir * (speed_ * static_cast<float>(dt));
    }

    const float half = size_ * 0.5f;
    const float max_x = static_cast<float>(get_width()) - half;
    const float max_y = static_cast<float>(get_height()) - half;
    if (pos_.x < half)
      pos_.x = half;
    if (pos_.y < half)
      pos_.y = half;
    if (pos_.x > max_x)
      pos_.x = max_x;
    if (pos_.y > max_y)
      pos_.y = max_y;
  }

  void on_draw() override {
    clear_background(WEFT_WHITE);

    const Rect box{pos_.x - size_ * 0.5f, pos_.y - size_ * 0.5f, size_, size_};
    draw_rect(box, WEFT_BLUE);
    draw_rect_lines(box, 2.0f, WEFT_BLACK);

    char buf[96];
    std::snprintf(buf, sizeof(buf), "pos: %.0f, %.0f", pos_.x, pos_.y);
    draw_text(buf, {12, 12}, 20, WEFT_RED);
    draw_text("WASD move  |  Q quit", {12, 38}, 18, WEFT_BLUE);
  }

private:
  Vec2 pos_{400.0f, 290.0f};
  float speed_ = 360.0f;
  float size_ = 56.0f;
};

int main() {
  MoveBox app;
  app.init(800, 580, "move box", 60);
  app.run();
  return 0;
}

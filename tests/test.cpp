#include "raylib.h"
#include "weft/application.hpp"
#include "weft/input.hpp"
#include "weft/render.hpp"
#include "weft/types.hpp"
#include <iostream>

using namespace std;
using namespace application;
using namespace input;
using namespace render;

Input inp;

class MyApp : public Application {
public:
  using Application::Application;

protected:
  void on_update(double dt) override {
    if (inp.is_key_released(Key::Q)) {
      kill();
    }
  }

  void on_draw() override { clear_background(WEFT_WHITE); }
};

MyApp app;

int main() {
  app.init(500, 500, "hello weft!", 60);

  app.run();

  return 0;
}

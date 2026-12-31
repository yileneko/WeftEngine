#include "weft/application.hpp"
#include <iostream>
#include <raylib.h>

using namespace std;

namespace application {
Application::~Application() {
  initialized_ = false;
  request_close_ = false;
  width_ = 0;
  height_ = 0;
};

void Application::init(int w, int h, const char *title) {
  InitWindow(w, h, title);

  width_ = w;
  height_ = h;

  initialized_ = true;
}

void Application::init(int w, int h, const char *title, int fps) {
  InitWindow(w, h, title);
  SetTargetFPS(fps);

  width_ = w;
  height_ = h;

  initialized_ = true;
}

void Application::run() {
  if (!this->initialized_) {
    cerr << "Application::run called before init" << endl;
  }

  while (!WindowShouldClose() && !request_close_) {
    const double dt = GetFrameTime();
    on_update(dt);

    BeginDrawing();
    on_draw();
    EndDrawing();
  }

  if (IsWindowReady())
    CloseWindow();
  initialized_ = false;
}

void Application::kill() { this->request_close_ = true; }

void Application::set_target_fps(int fps) { SetTargetFPS(fps); }

int Application::get_width() { return width_; }
int Application::get_height() { return height_; }
} // namespace application

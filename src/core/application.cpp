#include "weft/application.hpp"
#include <iostream>
#include <raylib.h>

using namespace std;

namespace application {
Application::~Application() {
  this->initialized_ = false;
  request_close_ = false;
};

void Application::init(int w, int h, const char *title) {
  InitWindow(w, h, title);

  this->initialized_ = true;
}

void Application::init(int w, int h, const char *title, int fps) {
  InitWindow(w, h, title);
  SetTargetFPS(fps);

  this->initialized_ = true;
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
  this->initialized_ = false;
}

void Application::kill() { this->request_close_ = true; }

void Application::set_target_fps(int fps) { SetTargetFPS(fps); }

} // namespace application

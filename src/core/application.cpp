#include "core/application.hpp"
#include <iostream>
#include <raylib.h>

using namespace std;

namespace application {
Application::~Application() { this->initialized_ = false; };

void Application::init(int w, int h, const char *title, int fps) {
  InitWindow(w, h, title);
  SetTargetFPS(fps);

  this->initialized_ = true;
}

void Application::run() {
  if (!this->initialized_) {
    cerr << "Application::run called before init" << endl;
  }

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawFPS(10, 10);
    EndDrawing();
  }
}

} // namespace application

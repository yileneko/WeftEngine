#pragma once

namespace application {
class Application {
public:
  Application() = default;
  virtual ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  void init(int w, int h, const char *title, int fps);
  virtual void run();

private:
  bool initialized_ = false;
};
} // namespace application

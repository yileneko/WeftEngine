#pragma once

namespace application {
class Application {
public:
  Application() = default;
  virtual ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  void init(int w, int h, const char *title);
  void init(int w, int h, const char *title, int fps);
  void run();
  void kill();
  void set_target_fps(int fps);

  int get_width();
  int get_height();

protected:
  virtual void on_update(double dt) {}
  virtual void on_draw() {}

private:
  int width_, height_;

  bool initialized_ = false;
  bool request_close_ = false;
};
} // namespace application

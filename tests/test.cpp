#include "core/application.hpp"

using namespace std;
using namespace application;

int main() {
  Application app;

  app.init(500, 500, "hello weft!", 60);

  app.run();

  return 0;
}

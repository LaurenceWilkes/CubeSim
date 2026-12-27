#include "maths.hpp"
#include "cube.hpp"
#include "renderer.hpp"

constexpr int width = 1280;
constexpr int height = 720;
constexpr double scale = 80.0;

constexpr double dt = 0.1;

int main() {
  Cube cube(0.8, 1.0);
  cube.setPosition({4.0, 0.0, 4.0});
  cube.setMomentum({0.3, 0.0, 0.1});
  cube.setAngularMomentum({1.2, 0.22, 1.0});
  Renderer r(width, height, scale);
  while (!r.shouldClose()) {
    r.beginFrame();
    cube.update(0.01);
    r.draw(cube);
    r.endFrame();
  }
  return 0;
} // main

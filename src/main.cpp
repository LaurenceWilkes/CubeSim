#include "maths.hpp"
#include "cube.hpp"
#include "renderer.hpp"
#include "walls.hpp"

constexpr int width = 1280;
constexpr int height = 720;
constexpr double scale = 80.0;

constexpr double dt = 0.01;

int main() {
  Cube cube(2.8, 1.0);
  cube.setPosition({4.0, 0.0, 4.0});
  cube.setMomentum({1.7, 0.0, 1.9});
  cube.setAngularMomentum({0.2, 0.22, 0.3});
  Renderer r(width, height, scale);
  const std::array<Wall, 4> walls{{
    {{ 1, 0,  0}, 0},
    {{-1, 0,  0}, -width / scale},
    {{ 0, 0,  1}, 0},
    {{ 0, 0, -1}, -height / scale},
  }};
  while (!r.shouldClose()) {
    r.beginFrame();
    cube.update(dt);
    for (const Wall& wall : walls) {
      if (auto collision = wall.detect(cube)) {
        cube.resolve(*collision);
      }
    }
    r.draw(cube);
    r.endFrame();
  }
  return 0;
} // main

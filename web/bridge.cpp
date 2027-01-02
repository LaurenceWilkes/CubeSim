#include <array>
#include <emscripten.h>
#include "cube.hpp"
#include "wall.hpp"

namespace {
  Cube cube(2.8, 1.0);
  std::array<Wall, 4> walls;
  double xyz[24];
}

extern "C" {
  EMSCRIPTEN_KEEPALIVE
  void startCube(double x, double z) {
    cube.position = {x, 0.0, z};
    cube.orientation = {};
    cube.momentum = {1.8, 0.0, 1.5};
    cube.angularMomentum = {0.1, 0.22, 0.03};
  }

  EMSCRIPTEN_KEEPALIVE
  void setBounds(double width, double height) {
    walls = {{
      {{ 1, 0,  0}, 0},
      {{-1, 0,  0}, -width},
      {{ 0, 0,  1}, 0},
      {{ 0, 0, -1}, -height}
    }};
  }

  EMSCRIPTEN_KEEPALIVE
  void cubeStep() {
    cube.update(0.01);
    for (const Wall& wall : walls) {
      if (auto collision = wall.detect(cube))
        collision->resolve();
    }
  }

  EMSCRIPTEN_KEEPALIVE
  const double* vertices() {
    const auto corners = cube.corners();
    for (int i = 0; i < 8; ++i) {
      xyz[3*i]     = corners[i].x;
      xyz[3*i + 1] = corners[i].y;
      xyz[3*i + 2] = corners[i].z;
    }
    return xyz;
  }

}

#pragma once

#include <array>

#include "maths.hpp"
#include "cube.hpp"

struct Collision {
  Cube& c;
  Vect normal;
  std::array<Vect, 8> points;
  int count = 0;
  double depth = 0;

  void resolve() const;
};

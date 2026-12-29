#pragma once

#include <optional>
#include <array>

#include "maths.hpp"
#include "cube.hpp"

struct Collision {
  Vect normal;
  std::array<Vect, 8> points;
  int count = 0;
  double depth = 0;
};

struct Wall {
  Vect normal;
  double offset;

  double dist(const Vect& pt) const;
  std::optional<Collision> detect(const Cube& c) const;
};


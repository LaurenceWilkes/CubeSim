#pragma once

#include <optional>

#include "maths.hpp"
#include "cube.hpp"
#include "collision.hpp"

struct Wall {
  Vect normal;
  double offset;

  double dist(const Vect& pt) const;

  std::optional<Collision> detect(Cube& c) const;
};


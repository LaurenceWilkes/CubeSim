#include <algorithm>
#include <optional>

#include "cube.hpp"
#include "wall.hpp"

double Wall::dist(const Vect& pt) const {
  return normal.dot(pt) - offset;
}

std::optional<Collision> Wall::detect(Cube& cube) const {
  if (dist(cube.position) > cube.radius) return std::nullopt;

  Collision col{cube};
  for (const Vect& corner : cube.corners()) {
    double distance = dist(corner);
    if (distance <= 0) {
      col.points[col.count++] = corner;
      col.depth = std::max(col.depth, -distance);
    }
  }
  col.normal = normal;

  if (col.count == 0) return std::nullopt;
  return col;
}


#pragma once

#include <array>
#include "maths.hpp"

using Corners = std::array<Vect, 8>;

struct Cube {
  const double side;
  const double mass;

  const double invMass;
  const double invInertia;
  const double radius;

  Vect position;
  Quat orientation;
  Vect momentum;
  Vect angularMomentum;

  Cube(double side, double mass);

  Vect velocity() const;
  Vect angularVelocity() const;

  void update(double dt);

  Corners corners() const;

  void applyImpulse(const Vect& impulse, const Vect& point);
}; // Cube


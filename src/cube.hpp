#pragma once

#include <array>
#include "maths.hpp"

using Corners = std::array<Vect, 8>;

struct Cube {
  double side;
  double mass;

  double invMass;
  double invInertia;
  double radius;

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


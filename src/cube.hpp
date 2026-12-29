#pragma once

#include <array>
#include "maths.hpp"

using Corners = std::array<Vect, 8>;
struct Collision;

// Should this be a struct?
class Cube {
public:
  Cube(double side, double mass);

  Vect velocity() const;
  Vect angularVelocity() const;

  double getSide() const;
  const Vect& getPosition() const;

  void setPosition(Vect position);
  void setMomentum(Vect position);
  void setAngularMomentum(Vect position);

  void update(double dt);

  Corners corners() const;

  void applyImpulse(const Vect& impulse, const Vect& point);

  void resolve(const Collision& col);

private:
  double side_;
  double mass_;

  Vect position_;
  Quat orientation_;
  Vect momentum_;
  Vect angularMomentum_;
}; // Cube


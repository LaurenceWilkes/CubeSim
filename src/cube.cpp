#include "cube.hpp"
#include "maths.hpp"
#include "wall.hpp"

Cube::Cube(double side, double mass) : side(side), mass(mass) {
  invMass = 1.0 / mass;
  invInertia = side * side * mass / 6.0;
  radius = std::sqrt(3.0) * side / 2.0;
}

Vect Cube::velocity() const { return momentum / mass; }

Vect Cube::angularVelocity() const {
  return angularMomentum / (mass * side * side / 6.0);
}

void Cube::update(double dt) {
  position += velocity() * dt;

  Quat rotation = Quat::fromRotationVector(angularVelocity() * dt);
  orientation = rotation * orientation;
  orientation.normalise();
}

Corners Cube::corners() const {
  double hs = side / 2;
  return {
    orientation.rotate({-hs, -hs, -hs}) + position,
    orientation.rotate({-hs, -hs,  hs}) + position,
    orientation.rotate({-hs,  hs, -hs}) + position,
    orientation.rotate({-hs,  hs,  hs}) + position,
    orientation.rotate({ hs, -hs, -hs}) + position,
    orientation.rotate({ hs, -hs,  hs}) + position,
    orientation.rotate({ hs,  hs, -hs}) + position,
    orientation.rotate({ hs,  hs,  hs}) + position,
  };
}

void Cube::applyImpulse(const Vect& impulse, const Vect& point) {
  momentum += impulse;
  angularMomentum += (point - position).cross(impulse);
}

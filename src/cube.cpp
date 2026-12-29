#include <algorithm>

#include "cube.hpp"
#include "maths.hpp"
#include "walls.hpp"

Cube::Cube(double side, double mass) : side_(side), mass_(mass) {}

Vect Cube::velocity() const {
  return momentum_ / mass_;
}

Vect Cube::angularVelocity() const {
  return angularMomentum_ / (mass_ * side_ * side_ / 6.0);
}

double Cube::getSide() const { return side_; }
const Vect& Cube::getPosition() const { return position_; }

void Cube::setPosition(Vect position) {
  position_ = position;
} // setPosition

void Cube::setMomentum(Vect momentum) {
  momentum_ = momentum;
} // setMomentum

void Cube::setAngularMomentum(Vect angularMomentum) {
  angularMomentum_ = angularMomentum;
} // setMomentum

void Cube::update(double dt) {
  position_ += velocity() * dt;

  Quat rotation = Quat::fromRotationVector(angularVelocity() * dt);
  orientation_ = rotation * orientation_;
  orientation_.normalise();
}

Corners Cube::corners() const {
  double hs = side_ / 2;
  return {
    orientation_.rotate({-hs, -hs, -hs}) + position_,
    orientation_.rotate({-hs, -hs,  hs}) + position_,
    orientation_.rotate({-hs,  hs, -hs}) + position_,
    orientation_.rotate({-hs,  hs,  hs}) + position_,
    orientation_.rotate({ hs, -hs, -hs}) + position_,
    orientation_.rotate({ hs, -hs,  hs}) + position_,
    orientation_.rotate({ hs,  hs, -hs}) + position_,
    orientation_.rotate({ hs,  hs,  hs}) + position_,
  };
}

void Cube::applyImpulse(const Vect& impulse, const Vect& point) {
  momentum_ += impulse;
  angularMomentum_ += (point - position_).cross(impulse);
}

void Cube::resolve(const Collision& col) {
  if (col.count == 0) return;

  Vect point{};
  for (int i = 0; i < col.count; ++i) {
    point += col.points[i];
  }
  point = point / col.count;

  Vect r = point - position_;
  double u = col.normal.dot(velocity() + angularVelocity().cross(r));

  if (u < 0) {
    Vect q = r.cross(col.normal);
    double j = -2.0 * u * mass_ / (1.0 + 6.0 * q.dot(q) / (side_ * side_));
    applyImpulse(col.normal * j, point);
  }

  position_ += col.normal * col.depth;
}

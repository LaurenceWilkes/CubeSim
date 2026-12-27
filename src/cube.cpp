#include "cube.hpp"
#include "maths.hpp"

Cube::Cube(double side, double mass) : side_(side), mass_(mass) {
  radius_ = std::sqrt(3 * side * side / 4);
}

Vect Cube::velocity() const {
  return momentum_ / mass_;
}

Vect Cube::angularVelocity() const {
  return angularMomentum_ / mass_;
}

const Vect& Cube::getPosition() const {
  return position_;
}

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

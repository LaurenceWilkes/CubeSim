#pragma once

#include "maths.hpp"

struct Corners {
  Vect mmm;
  Vect mmp;
  Vect mpm;
  Vect mpp;
  Vect pmm;
  Vect pmp;
  Vect ppm;
  Vect ppp;
}; // Corners

class Cube {
public:
  Cube(double side, double mass);

  Vect velocity() const;
  Vect angularVelocity() const;

  const Vect& getPosition() const;

  void setPosition(Vect position);
  void setMomentum(Vect position);
  void setAngularMomentum(Vect position);

  void update(double dt);

  Corners corners() const;

private:
  double side_;
  double radius_;

  double mass_;

  Vect position_;
  Quat orientation_;
  Vect momentum_;
  Vect angularMomentum_;
}; // Cube


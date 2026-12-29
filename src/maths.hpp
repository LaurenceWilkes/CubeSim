#pragma once

#include <cmath>

struct Vect {
  double x = 0, y = 0, z = 0;

  double norm() const { return std::sqrt(x * x + y * y + z * z); }

  Vect operator/(double a) const { return {x / a, y / a, z / a}; }
  Vect operator*(double a) const { return {x * a, y * a, z * a}; }
  Vect operator+(const Vect& v) const {
    return {v.x + x, v.y + y, v.z + z};
  }
  Vect operator-(const Vect& v) const { return {x - v.x, y - v.y, z - v.z}; }
  Vect& operator+=(const Vect& rhs) {
    x += rhs.x; y += rhs.y; z += rhs.z;
    return *this;
  }
  inline double dot(const Vect& o) const { return x*o.x + y*o.y + z*o.z; }
  inline Vect cross(const Vect& o) const {
    return {
      y*o.z - z*o.y,
      z*o.x - x*o.z,
      x*o.y - y*o.x,
    };
  }
}; // Vect

struct Quat {
  double w = 1, x = 0, y = 0, z = 0;

  void normalise() {
    double n = std::sqrt(w * w + x * x + y * y + z * z);
    w /= n; x /= n; y /= n; z /= n;
  }

  Quat operator*(const Quat& q) const {
    return {
      w * q.w - x * q.x - y * q.y - z * q.z,
      w * q.x + x * q.w + y * q.z - z * q.y,
      w * q.y - x * q.z + y * q.w + z * q.x,
      w * q.z + x * q.y - y * q.x + z * q.w
    };
  }

  Quat conjugate() const { return {w, -x, -y, -z}; }

  Vect rotate(const Vect& v) const {
    Quat p{0, v.x, v.y, v.z};
    Quat r = (*this) * p * conjugate();
    return {r.x, r.y, r.z};
  }

  static Quat fromRotationVector(const Vect& v) {
    double theta = v.norm();
    if (theta == 0) return {};
    double s = std::sin(theta / 2) / theta;
    return { std::cos(theta / 2), s * v.x, s * v.y, s * v.z };
  }
}; // Quat

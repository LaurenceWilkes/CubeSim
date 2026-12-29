#include "collision.hpp"
#include "cube.hpp"

void Collision::resolve() const {
  if (count == 0) return;

  Vect point{};
  for (int i = 0; i < count; ++i) { point += points[i]; }
  point = point / count;

  Vect r = point - c.position;
  double u = normal.dot(c.velocity() + c.angularVelocity().cross(r));

  if (u < 0) {
    Vect q = r.cross(normal);
    double j = -2.0 * u / (c.invMass + c.invInertia * q.dot(q));
    c.applyImpulse(normal * j, point);
  }

  c.position += normal * depth;
}

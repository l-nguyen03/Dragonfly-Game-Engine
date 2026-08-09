#ifndef DRAGONFLY_VECTOR_HPP
#define DRAGONFLY_VECTOR_HPP

#include <cmath>

namespace df {

struct Vector {
  float x;
  float y;

  static consteval Vector Zero() { return {.x = 0.0, .y = 0.0}; }
};

Vector operator+(Vector u, Vector v) {
  return {.x = v.x + u.x, .y = v.y + u.y};
}

float operator*(Vector u, Vector v) { return (u.x * v.x) + (u.y * v.y); }

bool operator==(Vector u, Vector v) { return (u.x == v.x) && (u.y == v.y); }
bool operator!=(Vector u, Vector v) { return !(u == v); }

constexpr float InnerProduct(Vector u, Vector v) { return u * v; }

constexpr float Magnitude(Vector v) noexcept {
  return std::sqrt(InnerProduct(v, v));
}

Vector Scale(float scalar, Vector u) {
  return {.x = u.x * scalar, .y = u.y * scalar};
}

constexpr Vector Normalize(Vector v) noexcept {
  if (v == Vector::Zero()) {
    return Vector::Zero();
  }
  return Scale(1.F / Magnitude(v), v);
}
}  // namespace df
#endif  // DRAGONFLY_VECTOR_HPP

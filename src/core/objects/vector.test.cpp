#include "objects/vector.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace {

constexpr float kEpsilon = 1e-5F;

bool VectorsNear(df::Vector a, df::Vector b, float eps = kEpsilon) {
  return std::fabs(a.x - b.x) <= eps && std::fabs(a.y - b.y) <= eps;
}

}  // namespace

TEST(VectorZero, IsOrigin) {
  const df::Vector z = df::Vector::Zero();
  EXPECT_FLOAT_EQ(z.x, 0.F);
  EXPECT_FLOAT_EQ(z.y, 0.F);
}

TEST(VectorAdd, ComponentWiseSum) {
  const df::Vector sum =
      df::Vector{.x = 1.F, .y = 2.F} + df::Vector{.x = 3.F, .y = 4.F};
  EXPECT_FLOAT_EQ(sum.x, 4.F);
  EXPECT_FLOAT_EQ(sum.y, 6.F);
}

TEST(VectorAdd, ZeroIsIdentity) {
  const df::Vector v{.x = 1.5F, .y = -2.F};
  EXPECT_EQ(v + df::Vector::Zero(), v);
  EXPECT_EQ(df::Vector::Zero() + v, v);
}

TEST(VectorDot, OrthogonalIsZero) {
  const df::Vector i{.x = 1.F, .y = 0.F};
  const df::Vector j{.x = 0.F, .y = 1.F};
  EXPECT_FLOAT_EQ(i * j, 0.F);
  EXPECT_FLOAT_EQ(df::InnerProduct(i, j), 0.F);
}

TEST(VectorDot, SelfDotIsSquaredLength) {
  const df::Vector v{.x = 3.F, .y = 4.F};
  EXPECT_FLOAT_EQ(v * v, 25.F);
  EXPECT_FLOAT_EQ(df::InnerProduct(v, v), 25.F);
}

TEST(VectorDot, OperatorMatchesInnerProduct) {
  const df::Vector u{.x = -2.F, .y = 5.F};
  const df::Vector v{.x = 1.F, .y = 3.F};
  EXPECT_FLOAT_EQ(u * v, df::InnerProduct(u, v));
}

TEST(VectorEquality, EqualVectors) {
  const df::Vector a{.x = 1.F, .y = 2.F};
  const df::Vector b{.x = 1.F, .y = 2.F};
  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a != b);
}

TEST(VectorEquality, UnequalVectors) {
  const df::Vector a{.x = 1.F, .y = 2.F};
  const df::Vector b{.x = 1.F, .y = 3.F};
  EXPECT_TRUE(a != b);
  EXPECT_FALSE(a == b);
}

TEST(VectorMagnitude, ZeroIsZero) {
  EXPECT_FLOAT_EQ(df::Magnitude(df::Vector::Zero()), 0.F);
}

TEST(VectorMagnitude, ThreeFourFive) {
  EXPECT_FLOAT_EQ(df::Magnitude(df::Vector{.x = 3.F, .y = 4.F}), 5.F);
}

TEST(VectorMagnitude, NonNegative) {
  EXPECT_GE(df::Magnitude(df::Vector{.x = -3.F, .y = -4.F}), 0.F);
}

TEST(VectorScale, DoublesComponents) {
  const df::Vector scaled = df::Scale(2.F, df::Vector{.x = 1.F, .y = 2.F});
  EXPECT_FLOAT_EQ(scaled.x, 2.F);
  EXPECT_FLOAT_EQ(scaled.y, 4.F);
}

TEST(VectorScale, ZeroScalarYieldsZero) {
  const df::Vector v{.x = 7.F, .y = -3.F};
  EXPECT_EQ(df::Scale(0.F, v), df::Vector::Zero());
}

TEST(VectorNormalize, ZeroStaysZero) {
  EXPECT_EQ(df::Normalize(df::Vector::Zero()), df::Vector::Zero());
}

TEST(VectorNormalize, UnitLength) {
  const df::Vector n = df::Normalize(df::Vector{.x = 3.F, .y = 4.F});
  EXPECT_NEAR(df::Magnitude(n), 1.F, kEpsilon);
}

TEST(VectorNormalize, PreservesDirection) {
  const df::Vector v{.x = 3.F, .y = 4.F};
  const df::Vector n = df::Normalize(v);
  // Same ray: n should be parallel to v and point the same way.
  EXPECT_TRUE(VectorsNear(n, df::Vector{.x = 0.6F, .y = 0.8F}));
  EXPECT_GT(v * n, 0.F);
}

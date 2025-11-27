#include <gtest/gtest.h>

#include "vector.hpp"

TEST(test_vector, magnitude_zero) {
  render::vector const vec{0.0, 0.0, 0.0};
  EXPECT_EQ(vec.magnitude(), 0.0);
}

TEST(test_vector, magnitude_positive) {
  render::vector const vec{3.0, 4.0, 0.0};
  EXPECT_EQ(vec.magnitude(), 5.0);
}

// First ever new tests 28/09
TEST(test_vector, cross_product) {
  render::vector const vec1{1.0, 0.0, 0.0};
  render::vector const vec2{0.0, 1.0, 0.0};
  render::vector const cross = vec1.cross(vec2);
  EXPECT_EQ(cross.magnitude(), 1.0);
  EXPECT_EQ(cross.dot(render::vector{0.0, 0.0, 1.0}), 1.0);  // Cross product should be along z-axis
}

TEST(test_vector, dot_product) {
  render::vector const vec1{1.0, 2.0, 3.0};
  render::vector const vec2{4.0, -5.0, 6.0};
  EXPECT_EQ(vec1.dot(vec2), 12.0);  // 1*4 + 2*(-5) + 3*6 = 4 - 10 + 18 = 12
}

// Additional tests for arithmetic operations (added 28/09)
TEST(test_vector, addition) {
  render::vector const vec1{1.0, 2.0, 3.0};
  render::vector const vec2{4.0, 5.0, 6.0};
  render::vector const sum = vec1 + vec2;
  EXPECT_EQ(sum.dot(render::vector{1.0, 1.0, 1.0}), 21.0);  // 5 + 7 + 9 = 21
}

TEST(test_vector, subtraction) {
  render::vector const vec1{4.0, 5.0, 6.0};
  render::vector const vec2{1.0, 2.0, 3.0};
  render::vector const diff = vec1 - vec2;
  EXPECT_EQ(diff.dot(render::vector{1.0, 1.0, 1.0}), 9.0);  // 3 + 3 + 3 = 9
}

TEST(test_vector, scalar_multiplication) {
  render::vector const vec{1.0, -2.0, 3.0};
  double const scalar         = 3.0;
  render::vector const scaled = vec * scalar;
  EXPECT_EQ(scaled.dot(render::vector{1.0, 1.0, 1.0}), 6.0);  // 3 - 6 + 9 = 6
}

// Test commutativity of scalar multiplication (Added 29/09)
TEST(test_vector, scalar_multiplication_commutative) {
  render::vector const vec{1.0, -2.0, 3.0};
  double const scalar          = 3.0;
  render::vector const scaled1 = vec * scalar;
  render::vector const scaled2 = scalar * vec;  // Using friend function
  EXPECT_EQ(scaled1.dot(render::vector{1.0, 1.0, 1.0}), scaled2.dot(render::vector{1.0, 1.0, 1.0}));
}

TEST(test_vector, addition_components) {
  render::vector const vec1{1.0, 2.0, 3.0};
  render::vector const vec2{4.0, 5.0, 6.0};
  render::vector const sum = vec1 + vec2;

  // Check each component individually using getX, getY, getZ
  EXPECT_DOUBLE_EQ(sum.getX(), 5.0);
  EXPECT_DOUBLE_EQ(sum.getY(), 7.0);
  EXPECT_DOUBLE_EQ(sum.getZ(), 9.0);
}

TEST(test_vector, subtraction_components) {
  render::vector const vec1{4.0, 5.0, 6.0};
  render::vector const vec2{1.0, 2.0, 3.0};
  render::vector const diff = vec1 - vec2;

  EXPECT_DOUBLE_EQ(diff.getX(), 3.0);
  EXPECT_DOUBLE_EQ(diff.getY(), 3.0);
  EXPECT_DOUBLE_EQ(diff.getZ(), 3.0);
}

TEST(test_vector, scalar_multiplication_components) {
  render::vector const vec{1.0, -2.0, 3.0};
  double const scalar         = 3.0;
  render::vector const scaled = vec * scalar;

  EXPECT_DOUBLE_EQ(scaled.getX(), 3.0);
  EXPECT_DOUBLE_EQ(scaled.getY(), -6.0);
  EXPECT_DOUBLE_EQ(scaled.getZ(), 9.0);
}

// 08/10
//  testing the reflect function.
TEST(test_vector, reflect_at_45_degrees) {
  //  Create an incoming vector (v) and a surface normal (n).
  render::vector const v(1, -1, 0);
  render::vector const n(0, 1, 0);

  // Call the reflect function.
  render::vector const r = render::vector::reflect(v, n);

  // Check if the result is a perfect reflection (1, 1, 0).
  // We use EXPECT_NEAR for floating-point numbers to avoid precision issues.
  EXPECT_NEAR(r.getX(), 1.0, 1e-9);
  EXPECT_NEAR(r.getY(), 1.0, 1e-9);
  EXPECT_NEAR(r.getZ(), 0.0, 1e-9);
}

// testing the refract function.
TEST(test_vector, refract_air_to_glass) {
  // Set up a scenario for light bending from air into glass.
  render::vector uv(0.5, -0.5, 0);
  uv = uv * (1.0 / uv.magnitude());  // Normalize the incoming vector
  render::vector const n(0, 1, 0);
  double const etai_over_etat = 1.0 / 1.5;  // Refractive index ratio

  // Call the refract function.
  render::vector const r = render::vector::refract(uv, n, etai_over_etat);

  // Check if the resulting vector matches pre-calculated values from Snell's Law.
  EXPECT_NEAR(r.getX(), 0.47140452, 1e-6);
  EXPECT_NEAR(r.getY(), -0.8819171, 1e-6);
  EXPECT_NEAR(r.getZ(), 0.0, 1e-6);
}

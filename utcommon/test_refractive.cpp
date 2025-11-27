#include "hit_record.hpp"
#include "ray.hpp"
#include "refractive.hpp"
#include "vector.hpp"
#include "gtest/gtest.h"
#include <memory>

// Test for normal refraction
TEST(RefractiveMaterial, SuccessfulRefraction) {
  auto glass_material = std::make_shared<render::refractive>("glass", 1.5);
  render::ray r_in({0, 1, 0}, {0, -1, 0});  // Ray coming straight down
  render::HitRecord test_rec;
  test_rec.p            = {0, 0, 0};
  test_rec.normal       = {0, 1, 0};
  test_rec.front_face   = true;  // Ray is outside the object
  test_rec.material_ptr = glass_material;

  render::vector attenuation;
  render::ray scattered({0, 0, 0}, {0, 0, 0});

  bool result = glass_material->scatter(r_in, test_rec, attenuation, scattered);

  ASSERT_TRUE(result);
  // Attenuation for refractive material is always white
  EXPECT_EQ(attenuation.getX(), 1.0);
  EXPECT_EQ(attenuation.getY(), 1.0);
  EXPECT_EQ(attenuation.getZ(), 1.0);
  // Refracted ray should continue in roughly the same direction
  EXPECT_NEAR(scattered.direction().getY(), -1.0, 1e-3);
}

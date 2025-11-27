#include "hit_record.hpp"
#include "metal.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include "gtest/gtest.h"
#include <memory>

// Test a perfect mirror reflection (diffusion = 0)
TEST(MetalMaterial, PerfectMirrorReflection) {
  auto perfect_mirror = std::make_shared<render::metal>("mirror", 0.9, 0.9, 0.9, 0.0);
  render::ray test_ray({0, 1, 1}, {0, -1, -1});  // Ray at 45 degrees
  render::HitRecord test_rec;
  test_rec.p            = {0, 0, 0};
  test_rec.normal       = {0, 1, 0};
  test_rec.material_ptr = perfect_mirror;

  render::vector attenuation;
  render::ray scattered({0, 0, 0}, {0, 0, 0});

  bool result = perfect_mirror->scatter(test_ray, test_rec, attenuation, scattered);

  ASSERT_TRUE(result);
  // For a 45-degree incoming ray, reflected should be at 45 degrees up
  // We normalize the result to compare it to a known unit vector
  render::vector direction_norm = scattered.direction() * (1.0 / scattered.direction().magnitude());
  EXPECT_NEAR(direction_norm.getY(), 0.707, 1e-3);
  EXPECT_NEAR(direction_norm.getZ(), -0.707, 1e-3);
  EXPECT_EQ(attenuation.getX(), 0.9);
}

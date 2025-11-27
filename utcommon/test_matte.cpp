#include "hit_record.hpp"
#include "matte.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include "gtest/gtest.h"
#include <memory>

TEST(MatteMaterial, ScatterReturnsCorrectAttenuationAndRay) {
  auto test_material = std::make_shared<render::matte>("test_matte", 0.8, 0.6, 0.2);
  render::ray test_ray({0, 0, 0}, {0, 0, -1});
  render::HitRecord test_rec;
  test_rec.p            = {1, 1, 1};
  test_rec.normal       = {0, 1, 0};
  test_rec.material_ptr = test_material;

  render::vector attenuation;
  render::ray scattered({0, 0, 0}, {0, 0, 0});

  bool result = test_material->scatter(test_ray, test_rec, attenuation, scattered);

  ASSERT_TRUE(result);
  EXPECT_EQ(attenuation.getX(), 0.8);
  EXPECT_EQ(attenuation.getY(), 0.6);
  EXPECT_EQ(attenuation.getZ(), 0.2);
  EXPECT_EQ(scattered.origin().getX(), 1.0);
}

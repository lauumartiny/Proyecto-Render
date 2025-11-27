#include <gtest/gtest.h>
#include <memory>

#include "hit_record.hpp"
#include "matte.hpp"
#include "metal.hpp"
#include "ray.hpp"
#include "vector.hpp"

TEST(test_materials, matte_scatter_behavior) {
  auto red_matte = std::make_shared<render::matte>("red", 1.0, 0.0, 0.0);
  render::ray const r_in({0, 0, 0}, {0, 0, 1});

  // These declarations now work correctly
  render::HitRecord rec;
  render::vector attenuation;
  render::ray scattered({0, 0, 0}, {0, 0, 0});

  rec.p            = {0, 0, 1};
  rec.normal       = {0, 0, -1};
  rec.material_ptr = red_matte;

  bool const result = red_matte->scatter(r_in, rec, attenuation, scattered);

  ASSERT_TRUE(result);
  EXPECT_DOUBLE_EQ(attenuation.getX(), 1.0);
  EXPECT_DOUBLE_EQ(scattered.origin().getX(), rec.p.getX());
}

TEST(test_materials, metal_perfect_reflection) {
  auto mirror = std::make_shared<render::metal>("mirror", 0.9, 0.9, 0.9, 0.0);
  render::ray const r_in({0, 1, 0}, {0, -1, 0});

  // These declarations now work correctly
  render::HitRecord rec;
  render::vector attenuation;
  render::ray scattered({0, 0, 0}, {0, 0, 0});

  rec.p            = {0, 0, 0};
  rec.normal       = {0, 1, 0};
  rec.material_ptr = mirror;

  mirror->scatter(r_in, rec, attenuation, scattered);

  EXPECT_NEAR(scattered.direction().getY(), 1.0, 1e-9);
}

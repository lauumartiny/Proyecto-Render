#include <cmath>
#include <gtest/gtest.h>
#include <random>

#include "image.hpp"
#include "point.hpp"
#include "ray.hpp"
#include "vector.hpp"

// Basic ray tests
TEST(test_ray, at_origin) {
  render::point const origin{1.0, 2.0, 3.0};
  render::vector const direction{0.0, 0.0, 1.0};
  render::ray const r{origin, direction};
  // At t=2, the position should be origin + direction * 2 = (1,2,3) + (0,0,2) = (1,2,5)
  render::point const p = r.at(2.0);
  EXPECT_DOUBLE_EQ(p.getX(), 1.0);
  EXPECT_DOUBLE_EQ(p.getY(), 2.0);
  EXPECT_DOUBLE_EQ(p.getZ(), 5.0);
}

// Testing ray generation from camera
TEST(test_ray, generate_camera_ray_randomness) {
  render::image const img(16, 9, 800, 2.2, render::point(0, 0, -10), render::point(0, 0, 0),
                          render::vector(0, 1, 0), 60.0, 10, 5, 13,
                          5'678,  // different seed
                          render::vector(0.25, 0.5, 1.0), render::vector(1.0, 1.0, 1.0));

  render::projection_window const pw = img.compute_projection_window();

  std::mt19937_64 rng = img.create_ray_rng();
  render::pixel_coords const pixel{250, 400};

  render::ray const r1 = render::generate_camera_ray(img, pw, pixel, rng);
  render::ray const r2 = render::generate_camera_ray(img, pw, pixel, rng);

  // Rays should differ slightly because RNG advanced between calls
  bool const different = std::abs(r1.direction().getX() - r2.direction().getX()) > 1e-6 or
                         std::abs(r1.direction().getY() - r2.direction().getY()) > 1e-6 or
                         std::abs(r1.direction().getZ() - r2.direction().getZ()) > 1e-6;
  EXPECT_TRUE(different);
}

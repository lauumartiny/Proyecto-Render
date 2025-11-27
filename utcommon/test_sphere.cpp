#include <gtest/gtest.h>
#include <memory>

#include "hit_record.hpp"
#include "matte.hpp"
#include "point.hpp"
#include "ray.hpp"
#include "sphere.hpp"
#include "vector.hpp"

/* Not valid anymore since spheres have materials now
TEST(test_sphere, defining_a_sphere) {
    render::sphere sph{2.0, 3.0, 2.0, 3};
    EXPECT_DOUBLE_EQ(sph.get_radius(), 3.0);
    render::point po{2.0, 3.0, 2.0};
    EXPECT_DOUBLE_EQ(po.sum(), sph.get_center().sum());
}
*/

// New test for spheres with materials

TEST(test_sphere, defining_a_sphere_with_material) {
  // Create a matte material with red reflectance
  auto red = std::make_shared<render::matte>("red", 1.0, 0.0, 0.0);

  // Create a sphere with that material
  render::sphere const sph{2.0, 3.0, 2.0, 3.0, red};

  // Radius check
  EXPECT_DOUBLE_EQ(sph.get_radius(), 3.0);

  // Center check
  render::point const po{2.0, 3.0, 2.0};
  EXPECT_DOUBLE_EQ(po.getX(), sph.get_center().getX());
  EXPECT_DOUBLE_EQ(po.getY(), sph.get_center().getY());
  EXPECT_DOUBLE_EQ(po.getZ(), sph.get_center().getZ());

  // Material check
  auto mat_ptr = sph.get_material();
  ASSERT_NE(mat_ptr, nullptr);  // make sure the material is not null

  // Downcast to matte to access reflectance
  auto matte_ptr = std::dynamic_pointer_cast<render::matte>(mat_ptr);
  ASSERT_NE(matte_ptr, nullptr);  // ensure it's really a matte

  render::vector const refl = matte_ptr->get_reflectance();
  EXPECT_DOUBLE_EQ(refl.magnitude(), render::vector(1.0, 0.0, 0.0).magnitude());
  EXPECT_DOUBLE_EQ(refl.dot(render::vector{1.0, 1.0, 1.0}), 1.0);  // R=1,G=0,B=0
}

// Test a ray that goes straight through the center of the sphere.
TEST(SphereIntersection, RayHitsCenter) {
  // Arrange: Create a sphere at the origin with radius 1.
  auto mat = std::make_shared<render::matte>("test_mat", 0, 0, 0);
  render::sphere const sph(0, 0, 0, 1.0, mat);
  // Arrange: Create a ray starting at z=-5, pointing along the positive z-axis.
  render::ray const r({0, 0, -5}, {0, 0, 1});
  render::HitRecord rec;

  // Act: Check for an intersection.
  bool const hit = sph.intersect(r, 0.0, 10.0, rec);

  // Assert: We should have a hit.
  ASSERT_TRUE(hit);
  // The hit should occur at t=4, which corresponds to the point (0, 0, -1).
  EXPECT_NEAR(rec.t, 4.0, 1e-9);
  EXPECT_NEAR(rec.p.getZ(), -1.0, 1e-9);
  // At that point, the normal should be pointing back towards the camera.
  EXPECT_NEAR(rec.normal.getZ(), -1.0, 1e-9);
}

// Test a ray that completely misses the sphere.
TEST(SphereIntersection, RayMisses) {
  // Arrange: Sphere at origin, but the ray is offset by 2 units on the y-axis.
  auto mat = std::make_shared<render::matte>("test_mat", 0, 0, 0);
  render::sphere const sph(0, 0, 0, 1.0, mat);
  render::ray const r({0, 2, -5}, {0, 0, 1});
  render::HitRecord rec;

  // Act & Assert: The intersect function should return false.
  EXPECT_FALSE(sph.intersect(r, 0.0, 10.0, rec));
}

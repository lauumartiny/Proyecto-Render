#include <gtest/gtest.h>
#include <memory>

#include "cylinder.hpp"
#include "hit_record.hpp"
#include "matte.hpp"
#include "metal.hpp"
#include "point.hpp"
#include "ray.hpp"
#include "vector.hpp"

/* Old test since cylinders have materials now
TEST(test_cylinder, defining_a_cylinder) {
    render::cylinder cyl{0.0, 0.0, 0.0, 2.5, 0.0, 0.0, 10.0};

    // Check radius
    EXPECT_DOUBLE_EQ(cyl.get_radius(), 2.5);

    // Check center coordinates
    render::point c = cyl.get_center();
    EXPECT_DOUBLE_EQ(c.getX(), 0.0);
    EXPECT_DOUBLE_EQ(c.getY(), 0.0);
    EXPECT_DOUBLE_EQ(c.getZ(), 0.0);

    // Check axis
    render::vector a = cyl.get_axis();
    EXPECT_DOUBLE_EQ(a.magnitude(), 10.0); // height is magnitude of axis
    EXPECT_DOUBLE_EQ(cyl.get_height(), 10.0);
}

TEST(test_cylinder, tilted_axis) {
    render::cylinder cyl{1.0, 2.0, 3.0, 1.0, 0.0, 3.0, 4.0};

    // Radius
    EXPECT_DOUBLE_EQ(cyl.get_radius(), 1.0);

    // Center
    render::point c = cyl.get_center();
    EXPECT_DOUBLE_EQ(c.getX(), 1.0);
    EXPECT_DOUBLE_EQ(c.getY(), 2.0);
    EXPECT_DOUBLE_EQ(c.getZ(), 3.0);

    // Height = magnitude of (0,3,4) = 5
    EXPECT_DOUBLE_EQ(cyl.get_height(), 5.0);
}
*/

TEST(test_cylinder, defining_a_cylinder_with_metal) {
  // Create a metal material with gray reflectance and diffusion factor
  auto shiny_metal = std::make_shared<render::metal>("shiny_metal", 0.8, 0.8, 0.8, 0.2);

  // Create a cylinder with that material
  render::cylinder const cyl{0.0, 0.0, 0.0, 2.5, 0.0, 0.0, 10.0, shiny_metal};

  // Radius
  EXPECT_DOUBLE_EQ(cyl.get_radius(), 2.5);

  // Center
  render::point const c = cyl.get_center();
  EXPECT_DOUBLE_EQ(c.getX(), 0.0);
  EXPECT_DOUBLE_EQ(c.getY(), 0.0);
  EXPECT_DOUBLE_EQ(c.getZ(), 0.0);

  // Axis & height
  render::vector const a = cyl.get_axis();
  EXPECT_DOUBLE_EQ(a.magnitude(), 10.0);
  EXPECT_DOUBLE_EQ(cyl.get_height(), 10.0);

  // Material check
  auto mat_ptr = cyl.get_material();
  ASSERT_NE(mat_ptr, nullptr);

  // Downcast to metal to check its properties
  auto metal_ptr = std::dynamic_pointer_cast<render::metal>(mat_ptr);
  ASSERT_NE(metal_ptr, nullptr);

  render::vector const refl = metal_ptr->get_reflectance();
  EXPECT_DOUBLE_EQ(refl.getX(), 0.8);
  EXPECT_DOUBLE_EQ(refl.getY(), 0.8);
  EXPECT_DOUBLE_EQ(refl.getZ(), 0.8);

  EXPECT_DOUBLE_EQ(metal_ptr->get_diffusion_factor(), 0.2);
}

TEST(test_cylinder, tilted_axis_with_metal) {
  auto shiny_metal = std::make_shared<render::metal>("shiny_metal", 0.5, 0.5, 0.5, 0.05);

  render::cylinder const cyl{1.0, 2.0, 3.0, 1.0, 0.0, 3.0, 4.0, shiny_metal};

  // Radius
  EXPECT_DOUBLE_EQ(cyl.get_radius(), 1.0);

  // Center
  render::point const c = cyl.get_center();
  EXPECT_DOUBLE_EQ(c.getX(), 1.0);
  EXPECT_DOUBLE_EQ(c.getY(), 2.0);
  EXPECT_DOUBLE_EQ(c.getZ(), 3.0);

  // Height = magnitude of (0,3,4) = 5
  EXPECT_DOUBLE_EQ(cyl.get_height(), 5.0);

  // Check material again
  auto metal_ptr = std::dynamic_pointer_cast<render::metal>(cyl.get_material());
  ASSERT_NE(metal_ptr, nullptr);

  EXPECT_DOUBLE_EQ(metal_ptr->get_reflectance().getX(), 0.5);
  EXPECT_DOUBLE_EQ(metal_ptr->get_diffusion_factor(), 0.05);
}

// Test a ray that hits the curved body of the cylinder.
TEST(CylinderIntersection, RayHitsBody) {
  // Arrange: Cylinder at origin, radius 1, height 2 (axis from y=-1 to y=1).
  auto mat = std::make_shared<render::matte>("test_mat", 0, 0, 0);
  render::cylinder const cyl(0, 0, 0, 1.0, 0, 2, 0, mat);
  // Arrange: Ray travels along the x-axis towards the cylinder.
  render::ray const r({-2, 0, 0}, {1, 0, 0});
  render::HitRecord rec;

  // Act: Check for an intersection.
  bool const hit = cyl.intersect(r, 0.0, 10.0, rec);

  // Assert: We should have a hit on the cylinder's side.
  ASSERT_TRUE(hit);
  // The hit should occur at t=1, which corresponds to the point (-1, 0, 0).
  EXPECT_NEAR(rec.t, 1.0, 1e-9);
  EXPECT_NEAR(rec.p.getX(), -1.0, 1e-9);
  // The normal should point away from the body, back towards the camera.
  EXPECT_NEAR(rec.normal.getX(), -1.0, 1e-9);
}

// Test a ray that comes from above and hits the top cap.
TEST(CylinderIntersection, RayHitsTopCap) {
  // Arrange: Cylinder at origin, radius 1, height 2 (from y=-1 to y=1).
  auto mat = std::make_shared<render::matte>("test_mat", 0, 0, 0);
  render::cylinder const cyl(0, 0, 0, 1.0, 0, 2, 0, mat);
  // Arrange: Ray comes from above (y=2), aimed straight down.
  render::ray const r({0, 2, 0}, {0, -1, 0});
  render::HitRecord rec;

  // Act: Check for an intersection.
  bool const hit = cyl.intersect(r, 0.0, 10.0, rec);

  // Assert: We should have a hit.
  ASSERT_TRUE(hit);
  // The hit should occur at t=1, which corresponds to the point (0, 1, 0).
  EXPECT_NEAR(rec.t, 1.0, 1e-9);
  EXPECT_NEAR(rec.p.getY(), 1.0, 1e-9);
  // The normal should be pointing up, along the positive y-axis.
  EXPECT_NEAR(rec.normal.getY(), 1.0, 1e-9);
}

// Test a ray that completely misses the cylinder.
TEST(CylinderIntersection, RayMisses) {
  // Arrange: Cylinder at origin, ray is offset far away on the x-axis.s
  auto mat = std::make_shared<render::matte>("test_mat", 0, 0, 0);
  render::cylinder const cyl(0, 0, 0, 1.0, 0, 2, 0, mat);
  render::ray const r({-2, 3, 0}, {1, 0, 0});  // Ray is too high (y=3) to hit.
  render::HitRecord rec;

  // Act & Assert: The intersect function should return false.
  EXPECT_FALSE(cyl.intersect(r, 0.0, 10.0, rec));
}

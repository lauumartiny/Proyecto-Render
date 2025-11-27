#include <cmath>
#include <gtest/gtest.h>

#include "image.hpp"
#include "ray.hpp"
#include "vector.hpp"

TEST(test_image, store_and_access_parameters) {
  // Construct an image with custom parameters
  render::image const img(4, 3,                            // aspect ratio width=4, height=3
                          1'200,                           // image width
                          2.2,                             // gamma
                          render::point(13, 2, 3),         // camera position
                          render::point(0, 0, 0),          // camera target
                          render::vector(0, 1, 0),         // camera north
                          20.0,                            // field of view
                          10,                              // samples per pixel
                          5,                               // max depth
                          45,                              // material RNG seed
                          133,                             // ray RNG seed
                          render::vector(0.25, 0.5, 1.0),  // background dark color
                          render::vector(1.0, 1.0, 1.0)    // background light color
  );

  // Check aspect ratio and dimensions
  EXPECT_EQ(img.get_aspect_ratio_width(), 4);
  EXPECT_EQ(img.get_aspect_ratio_height(), 3);
  EXPECT_EQ(img.get_image_width(), 1'200);
  EXPECT_EQ(img.get_image_height(), 1'200 * 3 / 4);  // derived from aspect ratio

  // Gamma
  EXPECT_DOUBLE_EQ(img.get_gamma(), 2.2);

  // Camera
  EXPECT_DOUBLE_EQ(img.get_camera_position().getX(), 13.0);
  EXPECT_DOUBLE_EQ(img.get_camera_position().getY(), 2.0);
  EXPECT_DOUBLE_EQ(img.get_camera_position().getZ(), 3.0);

  EXPECT_DOUBLE_EQ(img.get_camera_target().getX(), 0.0);
  EXPECT_DOUBLE_EQ(img.get_camera_target().getY(), 0.0);
  EXPECT_DOUBLE_EQ(img.get_camera_target().getZ(), 0.0);

  EXPECT_DOUBLE_EQ(img.get_camera_north().getX(), 0.0);
  EXPECT_DOUBLE_EQ(img.get_camera_north().getY(), 1.0);
  EXPECT_DOUBLE_EQ(img.get_camera_north().getZ(), 0.0);

  EXPECT_DOUBLE_EQ(img.get_field_of_view(), 20.0);

  // Rendering parameters
  EXPECT_EQ(img.get_samples_per_pixel(), 10);
  EXPECT_EQ(img.get_max_depth(), 5);

  // Seeds
  EXPECT_EQ(img.get_material_rng_seed(), 45);
  EXPECT_EQ(img.get_ray_rng_seed(), 133);

  // Background colors
  EXPECT_DOUBLE_EQ(img.get_background_dark_color().getX(), 0.25);
  EXPECT_DOUBLE_EQ(img.get_background_dark_color().getY(), 0.5);
  EXPECT_DOUBLE_EQ(img.get_background_dark_color().getZ(), 1.0);

  EXPECT_DOUBLE_EQ(img.get_background_light_color().getX(), 1.0);
  EXPECT_DOUBLE_EQ(img.get_background_light_color().getY(), 1.0);
  EXPECT_DOUBLE_EQ(img.get_background_light_color().getZ(), 1.0);
}

TEST(test_image, background_color_gradient) {
  render::image const img(4, 3, 800, 2.2, render::point(0, 0, 0), render::point(0, 0, -1),
                          render::vector(0, 1, 0), 60.0, 10, 5, 13, 19,
                          render::vector(0.25, 0.5, 1.0), render::vector(1.0, 1.0, 1.0));

  render::ray const downward(render::point(0, 0, 0), render::vector(0, -1, 0));
  render::vector const down_color = img.generate_background_color(downward);
  EXPECT_NEAR(down_color.getX(), img.get_background_light_color().getX(), 1e-12);
  EXPECT_NEAR(down_color.getY(), img.get_background_light_color().getY(), 1e-12);
  EXPECT_NEAR(down_color.getZ(), img.get_background_light_color().getZ(), 1e-12);

  render::ray const upward(render::point(0, 0, 0), render::vector(0, 1, 0));
  render::vector const up_color = img.generate_background_color(upward);
  EXPECT_NEAR(up_color.getX(), img.get_background_dark_color().getX(), 1e-12);
  EXPECT_NEAR(up_color.getY(), img.get_background_dark_color().getY(), 1e-12);
  EXPECT_NEAR(up_color.getZ(), img.get_background_dark_color().getZ(), 1e-12);

  render::ray const horizon(render::point(0, 0, 0), render::vector(0, 0, 1));
  render::vector const horizon_color = img.generate_background_color(horizon);
  EXPECT_NEAR(
      horizon_color.getX(),
      0.5 * (img.get_background_light_color().getX() + img.get_background_dark_color().getX()),
      1e-12);
  EXPECT_NEAR(
      horizon_color.getY(),
      0.5 * (img.get_background_light_color().getY() + img.get_background_dark_color().getY()),
      1e-12);
  EXPECT_NEAR(
      horizon_color.getZ(),
      0.5 * (img.get_background_light_color().getZ() + img.get_background_dark_color().getZ()),
      1e-12);
}

TEST(test_image, projection_window_tilted_camera_spec_convention) {
  // Define a tilted camera setup
  render::image const img(16, 9, 800, 2.2, render::point(0, 5, -10), render::point(0, 0, 0),
                          render::vector(0, 1, 0), 60.0, 10, 5, 13, 19,
                          render::vector(0.25, 0.5, 1.0), render::vector(1.0, 1.0, 1.0));

  // Compute the projection window
  render::projection_window const pw = img.compute_projection_window();

  // Ensure the computed values make sense
  // Check focal distance
  double const expected_df = std::sqrt(5.0 * 5.0 + 10.0 * 10.0);  // sqrt(125) = 11.1803
  EXPECT_NEAR(pw.df, expected_df, 1e-6);

  // Check window size from FOV
  double const expected_hp =
      2.0 * std::tan((60.0 * std::acos(-1.0) / 180.0) / 2.0) * expected_df;  // ~12.90
  double const expected_wp = expected_hp * (16.0 / 9.0);                     // ~22.93
  EXPECT_NEAR(pw.hp, expected_hp, 0.05);
  EXPECT_NEAR(pw.wp, expected_wp, 0.05);

  // Check perpendicularity
  double const dot_uv =
      pw.ph.getX() * pw.pv.getX() + pw.ph.getY() * pw.pv.getY() + pw.ph.getZ() * pw.pv.getZ();
  EXPECT_NEAR(dot_uv, 0.0, 1e-6);

  // With vf = P − D, the projection window is placed along +⃗vf,
  // so its origin is expected to have:
  // - Y coordinate slightly above the camera (since vf has positive Y)
  // - Z coordinate greater than the camera (since vf has positive Z)
  EXPECT_GT(pw.origin.getY(), 5.0);
  EXPECT_GT(pw.origin.getZ(), -10.0);

  // Ensure the origen is roughly near the target region
  EXPECT_NEAR(pw.origin.getZ(), 2.0, 3.0);
}

#include <gtest/gtest.h>
#include <sstream>

#ifdef image
 #undef image
#endif

#include "config_parser.hpp"  // parse_image_config
#include "image.hpp"          // <-- define render::image completamente

TEST(test_config_parser, parse_example) {
  // Ejemplo de config
  std::istringstream in("image_width: 400\n"
                        "gamma: 2.1\n"
                        "\n"
                        "camera_position: -5 2 1\n"
                        "camera_target: 0 0 -1\n"
                        "camera_north: 1 1 1\n"
                        "field_of_view: 45\n"
                        "samples_per_pixel: 300\n"
                        "max_depth: 3\n"
                        "background_dark_color: .5 .7 1\n"
                        "background_light_color: 1 1 1\n");

  render::image const img = render::parse_image_config(in);

  EXPECT_EQ(img.get_image_width(), 400);
  EXPECT_DOUBLE_EQ(img.get_gamma(), 2.1);

  auto p = img.get_camera_position();
  EXPECT_DOUBLE_EQ(p.getX(), -5.0);
  EXPECT_DOUBLE_EQ(p.getY(), 2.0);
  EXPECT_DOUBLE_EQ(p.getZ(), 1.0);

  auto t = img.get_camera_target();
  EXPECT_DOUBLE_EQ(t.getX(), 0.0);
  EXPECT_DOUBLE_EQ(t.getY(), 0.0);
  EXPECT_DOUBLE_EQ(t.getZ(), -1.0);

  auto n = img.get_camera_north();
  EXPECT_DOUBLE_EQ(n.getX(), 1.0);
  EXPECT_DOUBLE_EQ(n.getY(), 1.0);
  EXPECT_DOUBLE_EQ(n.getZ(), 1.0);

  EXPECT_DOUBLE_EQ(img.get_field_of_view(), 45.0);
  EXPECT_EQ(img.get_samples_per_pixel(), 300);
  EXPECT_EQ(img.get_max_depth(), 3);

  auto dark = img.get_background_dark_color();
  EXPECT_DOUBLE_EQ(dark.getX(), 0.5);
  EXPECT_DOUBLE_EQ(dark.getY(), 0.7);
  EXPECT_DOUBLE_EQ(dark.getZ(), 1.0);

  auto light = img.get_background_light_color();
  EXPECT_DOUBLE_EQ(light.getX(), 1.0);
  EXPECT_DOUBLE_EQ(light.getY(), 1.0);
  EXPECT_DOUBLE_EQ(light.getZ(), 1.0);

  // Aspect ratio por defecto 16:9
  EXPECT_EQ(img.get_aspect_ratio_width(), 16);
  EXPECT_EQ(img.get_aspect_ratio_height(), 9);
  EXPECT_EQ(img.get_image_height(), 400 * 9 / 16);
}

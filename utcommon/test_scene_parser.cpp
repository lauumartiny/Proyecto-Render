// test_scene_parser.cpp
#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

#include "cylinder.hpp"
#include "point.hpp"
#include "scene_parser.hpp"
#include "sphere.hpp"
#include "vector.hpp"

namespace {

  std::string sample_ok_scene() {
    // Tres materiales y dos objetos (1 esfera, 1 cilindro)
    // Notación alineada con tu parser actual.
    return "matte:       mat1 0 0.8 0.8\n"
           "metal:       metal1 0 0.8 0 2.0\n"
           "refractive:  ref99 1.3\n"
           "sphere:      1 2 3  0.65  mat1\n"
           "cylinder:    0 0 0  0.5  2 0 1  metal1\n";
  }

}  // namespace

// ------------------------- Tests -------------------------

TEST(test_scene_parser, parses_minimal_scene_ok) {
  std::istringstream in(sample_ok_scene());
  render::scene scn = render::parse_scene_stream(in);

  // Materiales
  ASSERT_EQ(scn.materials.size(), 3U);
  EXPECT_TRUE(scn.materials.contains("mat1"));
  EXPECT_TRUE(scn.materials.contains("metal1"));
  EXPECT_TRUE(scn.materials.contains("ref99"));
  EXPECT_NE(scn.materials.at("mat1"), nullptr);
  EXPECT_NE(scn.materials.at("metal1"), nullptr);
  EXPECT_NE(scn.materials.at("ref99"), nullptr);

  // Esferas
  ASSERT_EQ(scn.spheres.size(), 1U);
  render::sphere const & s = scn.spheres.front();
  EXPECT_DOUBLE_EQ(s.get_radius(), 0.65);
  render::point const c = s.get_center();
  EXPECT_DOUBLE_EQ(c.getX(), 1.0);
  EXPECT_DOUBLE_EQ(c.getY(), 2.0);
  EXPECT_DOUBLE_EQ(c.getZ(), 3.0);

  // Comprueba que la esfera usa exactamente el material "mat1" (mismo shared_ptr)
  auto m_mat1 = scn.materials.at("mat1");
  EXPECT_EQ(s.get_material(), m_mat1);

  // Cilindros
  ASSERT_EQ(scn.cylinders.size(), 1U);
  render::cylinder const & cy = scn.cylinders.front();
  EXPECT_DOUBLE_EQ(cy.get_radius(), 0.5);
  render::point const cc = cy.get_center();
  EXPECT_DOUBLE_EQ(cc.getX(), 0.0);
  EXPECT_DOUBLE_EQ(cc.getY(), 0.0);
  EXPECT_DOUBLE_EQ(cc.getZ(), 0.0);

  // Eje
  render::vector const ax = cy.get_axis();
  EXPECT_DOUBLE_EQ(ax.getX(), 2.0);
  EXPECT_DOUBLE_EQ(ax.getY(), 0.0);
  EXPECT_DOUBLE_EQ(ax.getZ(), 1.0);

  // Material del cilindro = "metal1"
  auto m_metal = scn.materials.at("metal1");
  EXPECT_EQ(cy.get_material(), m_metal);
}

TEST(test_scene_parser, unknown_label_throws) {
  std::string const txt = "unknown: 1 2 3\n";
  std::istringstream in(txt);
  EXPECT_THROW((void) render::parse_scene_stream(in), std::runtime_error);
}

TEST(test_scene_parser, duplicate_material_throws) {
  std::string const txt = "matte: m 0 0 0\n"
                          "matte: m 0.1 0.1 0.1\n";  // nombre repetido
  std::istringstream in(txt);
  EXPECT_THROW((void) render::parse_scene_stream(in), std::runtime_error);
}

TEST(test_scene_parser, object_with_missing_material_throws) {
  std::string const txt = "matte: m1 0 0 0\n"
                          "sphere: 0 0 0 1.0 not_found\n";  // material no existe
  std::istringstream in(txt);
  EXPECT_THROW((void) render::parse_scene_stream(in), std::runtime_error);
}

TEST(test_scene_parser, extra_data_in_line_throws) {
  std::string const txt = "matte: m 0 0 0 EXTRA\n";  // dato extra tras los parámetros válidos
  std::istringstream in(txt);
  EXPECT_THROW((void) render::parse_scene_stream(in), std::runtime_error);
}

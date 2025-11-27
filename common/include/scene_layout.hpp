#ifndef RENDER_SCENE_LAYOUT_HPP
#define RENDER_SCENE_LAYOUT_HPP

#include <memory>
#include <vector>

#include "cylinder.hpp"
#include "hit_record.hpp"
#include "image.hpp"
#include "sphere.hpp"

namespace render {

  class material;
  class ray;
  struct scene;

  class scene_aos_layout {
  public:
    scene_aos_layout() = default;
    explicit scene_aos_layout(scene const & src);

    static scene_aos_layout from_scene(scene const & src);

    [[nodiscard]] bool intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const;

  private:
    std::vector<sphere> spheres_;
    std::vector<cylinder> cylinders_;
  };

  class scene_soa_layout {
  public:
    scene_soa_layout() = default;
    explicit scene_soa_layout(scene const & src);

    static scene_soa_layout from_scene(scene const & src);

    [[nodiscard]] bool intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const;

  private:
    // Sphere data
    std::vector<double> sphere_center_x_;
    std::vector<double> sphere_center_y_;
    std::vector<double> sphere_center_z_;
    std::vector<double> sphere_radius_;
    std::vector<std::shared_ptr<material>> sphere_material_;

    // Cylinder data
    std::vector<double> cylinder_center_x_;
    std::vector<double> cylinder_center_y_;
    std::vector<double> cylinder_center_z_;
    std::vector<double> cylinder_radius_;
    std::vector<double> cylinder_axis_x_;
    std::vector<double> cylinder_axis_y_;
    std::vector<double> cylinder_axis_z_;
    std::vector<double> cylinder_axis_length_;
    std::vector<std::shared_ptr<material>> cylinder_material_;
  };

}  // namespace render

#endif  // RENDER_SCENE_LAYOUT_HPP

#ifndef RENDER_CYLINDER_HPP
#define RENDER_CYLINDER_HPP

#include "hit_record.hpp"
#include "material.hpp"
#include "point.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include <memory>  // for std::shared_ptr

namespace render {

  struct HitState;

  class cylinder {
  public:
    // Constructor
    cylinder(double cx, double cy, double cz, double r, double ax, double ay, double az,
             std::shared_ptr<material> m);

    // Accessors
    [[nodiscard]] render::point get_center() const { return center; }

    [[nodiscard]] double get_radius() const { return radius; }

    [[nodiscard]] render::vector get_axis() const { return axis; }

    [[nodiscard]] std::shared_ptr<material> get_material() const { return mat; }

    // Height = magnitude of the axis vector
    [[nodiscard]] double get_height() const { return axis.magnitude(); }

    bool intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const;

  private:
    render::point center;
    double radius;
    render::vector axis;
    std::shared_ptr<material> mat;
  };

}  // namespace render

#endif

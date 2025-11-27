#ifndef RENDER_SPHERE_HPP
#define RENDER_SPHERE_HPP

#include "hit_record.hpp"
#include "material.hpp"
#include "point.hpp"
#include <memory>  // for std::shared_ptr

// Each object (sphere, cylinder, etc.) has a material.
// We use std::shared_ptr<material> so that multiple objects can safely share
// the same material instance (e.g., many glass spheres).
// This avoids manual memory management and prevents slicing of derived materials
// (matte, metal, refractive). While std::unique_ptr would be more efficient,
// it would prevent material sharing, which is common in rendering systems.

namespace render {

  class sphere {
  public:
    sphere(double cx, double cy, double cz, double r, std::shared_ptr<material> m)
        : center{cx, cy, cz}, radius(r), mat(std::move(m)) { }

    [[nodiscard]] render::point get_center() const { return center; }

    [[nodiscard]] double get_radius() const { return radius; }

    [[nodiscard]] std::shared_ptr<material> get_material() const { return mat; }

    bool intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const;

  private:
    render::point center;
    double radius;
    std::shared_ptr<material> mat;
  };

}  // namespace render

#endif

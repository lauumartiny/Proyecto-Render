#include "sphere.hpp"
#include <cmath>

#include "hit_record.hpp"
#include "ray.hpp"
#include "vector.hpp"

namespace render {

  // This signature must perfectly match the one in sphere.hpp
  bool sphere::intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const {
    vector const oc = r.origin() - get_center();  // from vectors origin to center
    // coefficients for the qudratic equation
    auto a      = r.direction().dot(r.direction());
    auto half_b = oc.dot(r.direction());
    auto c      = oc.dot(oc) - get_radius() * get_radius();
    // calculate the discriminant to see the number of intersections
    auto discriminant = half_b * half_b - a * c;
    if (discriminant < 0) {
      return false;
    }
    auto sqrtd = std::sqrt(discriminant);
    // find the nearest intersection point
    auto root = (-half_b - sqrtd) / a;
    if (root < t_min or t_max < root) {
      root = (-half_b + sqrtd) / a;
      if (root < t_min or t_max < root) {
        return false;
      }
    }
    // hit record values
    rec.t                       = root;
    rec.p                       = r.at(rec.t);
    vector const outward_normal = (rec.p - get_center()) * (1.0 / get_radius());
    rec.set_face_normal(r, outward_normal);
    rec.material_ptr = get_material();

    return true;
  }

}  // namespace render

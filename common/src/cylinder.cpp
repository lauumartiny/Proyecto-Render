#include "cylinder.hpp"
#include "hit_record.hpp"
#include "material.hpp"
#include "ray.hpp"
#include <cmath>
#include <memory>
#include <utility>

namespace render {

  cylinder::cylinder(double cx, double cy, double cz, double r, double ax, double ay, double az,
                     std::shared_ptr<material> m)
      : center{cx, cy, cz}, radius{r}, axis{ax, ay, az}, mat(std::move(m)) { }

  // This special comment tells the linter to ignore the complexity warning for the next function.
  // It acknowledges that the geometry calculation is necessarily complex and self-contained.
  // NOLINTNEXTLINE(readability-function-size)
  bool cylinder::intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const {
    bool hit_found   = false;  // status of the intersecion test
    double closest_t = t_max;

    // --- Part 1: Intersection with the curved cylinder body ---
    vector const oc              = r.origin() - get_center();
    vector const axis_normalized = get_axis() * (1.0 / get_height());
    // coefficients of the quadratic equation
    auto a = r.direction().dot(r.direction()) - pow(r.direction().dot(axis_normalized), 2);
    auto b = 2 * (r.direction().dot(oc) -
                  (r.direction().dot(axis_normalized)) * (oc.dot(axis_normalized)));
    auto c = oc.dot(oc) - pow(oc.dot(axis_normalized), 2) - get_radius() * get_radius();
    auto discriminant = b * b - 4 * a * c;

    if (discriminant >= 0) {
      auto sqrtd               = std::sqrt(discriminant);
      double const half_height = get_height() / 2.0;
      // check both potential intersection points
      for (int i = 0; i < 2; ++i) {
        auto t = (i == 0) ? (-b - sqrtd) / (2 * a) : (-b + sqrtd) / (2 * a);
        if (t > t_min and t < closest_t) {
          point const hit_point = r.at(t);
          vector const hit_vec  = hit_point - get_center();
          // Project the hit vector onto the cylinder's axis to find how far along the axis the hit
          // is.
          double const projection = hit_vec.dot(axis_normalized);
          // Check if the hit point is on the finite cylinder (not just the infinite one).
          if (std::abs(projection) <= half_height) {
            hit_found           = true;
            closest_t           = t;
            rec.t               = t;
            rec.p               = hit_point;
            vector const normal = hit_vec - (axis_normalized * projection);
            rec.set_face_normal(r, normal);  // Removed the normalization to avoid dark spots
            rec.material_ptr = get_material();
          }
        }
      }
    }

    // --- Part 2: Intersection with the end caps ---
    point const top_center = get_center() + axis_normalized * (get_height() / 2.0);
    double denom           = r.direction().dot(axis_normalized);
    if (std::abs(denom) > 1e-8) {
      double const t = (top_center - r.origin()).dot(axis_normalized) / denom;
      if (t > t_min and t < closest_t) {
        if ((r.at(t) - top_center).magnitude() <= get_radius()) {
          hit_found = true;
          closest_t = t;
          rec.t     = t;
          rec.p     = r.at(t);
          rec.set_face_normal(r, axis_normalized);
          rec.material_ptr = get_material();
        }
      }
    }

    point const bottom_center = get_center() - axis_normalized * (get_height() / 2.0);
    denom                     = r.direction().dot(-axis_normalized);
    if (std::abs(denom) > 1e-8) {
      double const t = (bottom_center - r.origin()).dot(-axis_normalized) / denom;
      if (t > t_min and t < closest_t) {
        if ((r.at(t) - bottom_center).magnitude() <= get_radius()) {
          hit_found = true;
          closest_t = t;
          rec.t     = t;
          rec.p     = r.at(t);
          rec.set_face_normal(r, -axis_normalized);
          rec.material_ptr = get_material();
        }
      }
    }

    return hit_found;
  }

}  // namespace render

#include "scene_layout.hpp"
#include "hit_record.hpp"
#include "point.hpp"
#include "ray.hpp"
#include "scene_parser.hpp"
#include "vector.hpp"

#include <cmath>
#include <cstddef>
#include <memory>
#include <vector>

namespace render {

  namespace {

    struct RayInterval {
      ray r;
      double t_min = 0.0;
      double t_max = 0.0;
    };

    struct SphereIntersectionInput {
      point center;
      double radius;
      std::shared_ptr<material> material_ptr;
    };

    struct CylinderIntersectionInput {
      point center;
      vector axis;
      double axis_length;
      double radius;
      std::shared_ptr<material> material_ptr;
    };

    struct HitCandidate {
      bool has_hit = false;
      double t     = 0.0;
      point position;
      vector normal;
    };

    struct CylinderCap {
      point center;
      vector normal;
    };

    point make_point(double x, double y, double z) {
      return {x, y, z};
    }

    vector make_vector(double x, double y, double z) {
      return {x, y, z};
    }

    bool intersect_sphere(SphereIntersectionInput const & sphere, RayInterval const & interval,
                          HitRecord & rec) {
      vector const oc = interval.r.origin() - sphere.center;

      double const a            = interval.r.direction().dot(interval.r.direction());
      double const half_b       = oc.dot(interval.r.direction());
      double const c            = oc.dot(oc) - sphere.radius * sphere.radius;
      double const discriminant = half_b * half_b - a * c;
      if (discriminant < 0.0) {
        return false;
      }

      double const sqrtd = std::sqrt(discriminant);
      double root        = (-half_b - sqrtd) / a;
      if (root < interval.t_min or interval.t_max < root) {
        root = (-half_b + sqrtd) / a;
        if (root < interval.t_min or interval.t_max < root) {
          return false;
        }
      }

      rec.t                       = root;
      rec.p                       = interval.r.at(rec.t);
      vector const outward_normal = (rec.p - sphere.center) * (1.0 / sphere.radius);
      rec.set_face_normal(interval.r, outward_normal);
      rec.material_ptr = sphere.material_ptr;
      return true;
    }

    bool check_cylinder_side(CylinderIntersectionInput const & cylinder,
                             RayInterval const & interval, vector const & axis_normalized,
                             HitCandidate & candidate) {
      vector const oc = interval.r.origin() - cylinder.center;
      double const a  = interval.r.direction().dot(interval.r.direction()) -
                       std::pow(interval.r.direction().dot(axis_normalized), 2);
      double const b =
          2.0 * (interval.r.direction().dot(oc) -
                 (interval.r.direction().dot(axis_normalized)) * (oc.dot(axis_normalized)));
      double const c =
          oc.dot(oc) - std::pow(oc.dot(axis_normalized), 2) - cylinder.radius * cylinder.radius;
      double const discriminant = b * b - 4 * a * c;
      if (discriminant < 0.0 or a == 0.0) {
        return false;
      }
      double const sqrtd       = std::sqrt(discriminant);
      double const half_height = cylinder.axis_length / 2.0;
      bool hit                 = false;
      for (int i = 0; i < 2; ++i) {
        double const numerator = (i == 0) ? (-b - sqrtd) : (-b + sqrtd);
        double const root      = numerator / (2.0 * a);
        if (root <= interval.t_min or root >= interval.t_max) {
          continue;
        }
        if (candidate.has_hit and root >= candidate.t) {
          continue;
        }
        point const hit_point   = interval.r.at(root);
        vector const hit_vec    = hit_point - cylinder.center;
        double const projection = hit_vec.dot(axis_normalized);
        if (std::abs(projection) > half_height) {
          continue;
        }
        vector const normal = hit_vec - (axis_normalized * projection);
        candidate.has_hit   = true;
        candidate.t         = root;
        candidate.position  = hit_point;
        candidate.normal    = normal;
        hit                 = true;
      }

      return hit;
    }

    bool check_cylinder_cap(CylinderIntersectionInput const & cylinder,
                            RayInterval const & interval, CylinderCap const & cap,
                            HitCandidate & candidate) {
      double const denom = interval.r.direction().dot(cap.normal);
      if (std::abs(denom) <= 1e-8) {
        return false;
      }

      double const t = (cap.center - interval.r.origin()).dot(cap.normal) / denom;
      if (t <= interval.t_min or t >= interval.t_max) {
        return false;
      }
      if (candidate.has_hit and t >= candidate.t) {
        return false;
      }

      point const hit_point = interval.r.at(t);
      if ((hit_point - cap.center).magnitude() > cylinder.radius) {
        return false;
      }

      candidate.has_hit  = true;
      candidate.t        = t;
      candidate.position = hit_point;
      candidate.normal   = cap.normal;
      return true;
    }

    bool intersect_cylinder(CylinderIntersectionInput const & cylinder,
                            RayInterval const & interval, HitRecord & rec) {
      if (cylinder.axis_length <= 0.0) {
        return false;
      }

      vector const axis_normalized = cylinder.axis * (1.0 / cylinder.axis_length);

      HitCandidate candidate{};
      candidate.t = interval.t_max;

      bool hit = false;
      if (check_cylinder_side(cylinder, interval, axis_normalized, candidate)) {
        hit = true;
      }

      double const half_height = cylinder.axis_length / 2.0;
      CylinderCap const top_cap{cylinder.center + axis_normalized * half_height, axis_normalized};
      CylinderCap const bottom_cap{cylinder.center - axis_normalized * half_height,
                                   -axis_normalized};

      if (check_cylinder_cap(cylinder, interval, top_cap, candidate)) {
        hit = true;
      }

      if (check_cylinder_cap(cylinder, interval, bottom_cap, candidate)) {
        hit = true;
      }

      if (!hit or !candidate.has_hit) {
        return false;
      }

      rec.t = candidate.t;
      rec.p = candidate.position;
      rec.set_face_normal(interval.r, candidate.normal);
      rec.material_ptr = cylinder.material_ptr;
      return true;
    }

  }  // namespace

  scene_aos_layout::scene_aos_layout(scene const & src)
      : spheres_{src.spheres}, cylinders_{src.cylinders} { }

  scene_aos_layout scene_aos_layout::from_scene(scene const & src) {
    return scene_aos_layout{src};
  }

  bool scene_aos_layout::intersect(ray const & r, double t_min, double t_max,
                                   HitRecord & rec) const {
    HitRecord temp_rec;
    bool hit_anything     = false;
    double closest_so_far = t_max;

    for (auto const & sph : spheres_) {
      if (sph.intersect(r, t_min, closest_so_far, temp_rec)) {
        hit_anything   = true;
        closest_so_far = temp_rec.t;
        rec            = temp_rec;
      }
    }

    for (auto const & cyl : cylinders_) {
      if (cyl.intersect(r, t_min, closest_so_far, temp_rec)) {
        hit_anything   = true;
        closest_so_far = temp_rec.t;
        rec            = temp_rec;
      }
    }

    return hit_anything;
  }

  scene_soa_layout::scene_soa_layout(scene const & src) {
    sphere_center_x_.reserve(src.spheres.size());
    sphere_center_y_.reserve(src.spheres.size());
    sphere_center_z_.reserve(src.spheres.size());
    sphere_radius_.reserve(src.spheres.size());
    sphere_material_.reserve(src.spheres.size());

    for (auto const & sph : src.spheres) {
      point const center = sph.get_center();
      sphere_center_x_.push_back(center.getX());
      sphere_center_y_.push_back(center.getY());
      sphere_center_z_.push_back(center.getZ());
      sphere_radius_.push_back(sph.get_radius());
      sphere_material_.push_back(sph.get_material());
    }

    cylinder_center_x_.reserve(src.cylinders.size());
    cylinder_center_y_.reserve(src.cylinders.size());
    cylinder_center_z_.reserve(src.cylinders.size());
    cylinder_radius_.reserve(src.cylinders.size());
    cylinder_axis_x_.reserve(src.cylinders.size());
    cylinder_axis_y_.reserve(src.cylinders.size());
    cylinder_axis_z_.reserve(src.cylinders.size());
    cylinder_axis_length_.reserve(src.cylinders.size());
    cylinder_material_.reserve(src.cylinders.size());

    for (auto const & cyl : src.cylinders) {
      point const center = cyl.get_center();
      vector const axis  = cyl.get_axis();
      cylinder_center_x_.push_back(center.getX());
      cylinder_center_y_.push_back(center.getY());
      cylinder_center_z_.push_back(center.getZ());
      cylinder_radius_.push_back(cyl.get_radius());
      cylinder_axis_x_.push_back(axis.getX());
      cylinder_axis_y_.push_back(axis.getY());
      cylinder_axis_z_.push_back(axis.getZ());
      cylinder_axis_length_.push_back(cyl.get_height());
      cylinder_material_.push_back(cyl.get_material());
    }
  }

  scene_soa_layout scene_soa_layout::from_scene(scene const & src) {
    return scene_soa_layout{src};
  }

  bool scene_soa_layout::intersect(ray const & r, double t_min, double t_max,
                                   HitRecord & rec) const {
    HitRecord temp_rec;
    bool hit_anything     = false;
    double closest_so_far = t_max;

    for (std::size_t i = 0; i < sphere_radius_.size(); ++i) {
      SphereIntersectionInput const sphere_data{
        make_point(sphere_center_x_[i], sphere_center_y_[i], sphere_center_z_[i]),
        sphere_radius_[i], sphere_material_[i]};
      RayInterval const query{r, t_min, closest_so_far};
      if (intersect_sphere(sphere_data, query, temp_rec)) {
        hit_anything   = true;
        closest_so_far = temp_rec.t;
        rec            = temp_rec;
      }
    }

    for (std::size_t i = 0; i < cylinder_radius_.size(); ++i) {
      point const center =
          make_point(cylinder_center_x_[i], cylinder_center_y_[i], cylinder_center_z_[i]);
      vector const axis =
          make_vector(cylinder_axis_x_[i], cylinder_axis_y_[i], cylinder_axis_z_[i]);
      CylinderIntersectionInput const cylinder_data{center, axis, cylinder_axis_length_[i],
                                                    cylinder_radius_[i], cylinder_material_[i]};
      RayInterval const query{r, t_min, closest_so_far};
      if (intersect_cylinder(cylinder_data, query, temp_rec)) {
        hit_anything   = true;
        closest_so_far = temp_rec.t;
        rec            = temp_rec;
      }
    }

    return hit_anything;
  }

}  // namespace render

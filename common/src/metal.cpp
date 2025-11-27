#include "metal.hpp"
#include "hit_record.hpp"
#include "ray.hpp"
#include "vector.hpp"

namespace render {

  // calculating how the ray reflects on a metal surface

  bool metal::scatter(ray const & r_in, HitRecord const & rec, vector & attenuation,
                      ray & scattered) const {
    double const mag = r_in.direction().magnitude();
    // normalize the incoming rays direction vector
    vector const unit_direction = r_in.direction() * (1.0 / mag);
    // The formula d_r = d_o - 2(d_o ⋅ d_n)d_n is calculated inside this helper function.
    vector const reflected = vector::reflect(unit_direction, rec.normal);
    // resulting direction and reflectance
    scattered   = ray(rec.p, reflected + get_diffusion_factor() * vector::random_in_unit_sphere());
    attenuation = get_reflectance();

    // Ensure the scattered ray is not pointing inside the object
    return scattered.direction().dot(rec.normal) > 0;
  }

}  // namespace render

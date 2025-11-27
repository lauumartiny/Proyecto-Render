#include "refractive.hpp"
#include "hit_record.hpp"
#include "ray.hpp"
#include "utils.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>

namespace {

  double reflectance(double cosine, double ref_idx) {
    auto r0 = (1 - ref_idx) / (1 + ref_idx);
    r0      = r0 * r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
  }

}  // namespace

namespace render {

  bool refractive::scatter(ray const & r_in, HitRecord const & rec, vector & attenuation,
                           ray & scattered) const {
    // the resulting reflectance is always (1,1,1): does not absorb or change the color
    attenuation = render::vector(1.0, 1.0, 1.0);
    double const refraction_ratio =
        rec.front_face ? (1.0 / get_refraction_index()) : get_refraction_index();

    // Multiply by the inverse instead of dividing
    double const mag            = r_in.direction().magnitude();
    vector const unit_direction = r_in.direction() * (1.0 / mag);
    // determine the rerfaction angles
    double const cos_theta = std::min((-unit_direction).dot(rec.normal), 1.0);
    double const sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

    bool const cannot_refract = refraction_ratio * sin_theta > 1.0;
    // Initialize the vector with (0,0,0)
    vector direction(0, 0, 0);
    // if it cannot refract then it reflects

    if (cannot_refract or reflectance(cos_theta, refraction_ratio) > random_double()) {
      direction = vector::reflect(unit_direction, rec.normal);
    } else {
      // otherwise call refract helper function
      direction = vector::refract(unit_direction, rec.normal, refraction_ratio);
    }

    scattered = ray(rec.p, direction);
    return true;
  }

}  // namespace render

#include "image.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include <algorithm>  // for std::clamp
#include <cmath>      // for std::tan,
#include <numbers>
#include <random>  // for std::mt19937_64

namespace render {

  projection_window image::compute_projection_window() const {
    // 1. Focal vector
    vector const vf = camera_position - camera_target;

    // 2. Focal distance
    double const df = vf.magnitude();

    // 3. Projection window height
    double const fov_rad = field_of_view * std::numbers::pi_v<double> / 180.0;
    double const hp      = 2.0 * std::tan(fov_rad / 2.0) * df;

    // 4. Projection window width
    double const wp = hp * static_cast<double>(aspect_ratio_width) / aspect_ratio_height;

    // 5. Direction vectors (u and v)
    vector const vf_norm = vf.normalized();
    vector const u       = camera_north.cross(vf_norm).normalized();
    vector const v       = vf_norm.cross(u);

    // 6. Horizontal and vertical vectors
    vector const ph = wp * u;
    vector const pv = hp * (-1.0) * v;  // negative for downward y-axis

    // 7. Pixel step vectors
    int const image_height = get_image_height();
    vector const delta_x   = ph * (1.0 / image_width);
    vector const delta_y   = pv * (1.0 / image_height);

    // 8. Origin (upper-left pixel center)
    point const O = camera_position - vf - 0.5 * (ph + pv) + 0.5 * (delta_x + delta_y);

    // Return all values in a struct
    return {O, ph, pv, delta_x, delta_y, wp, hp, df};
  }

  std::mt19937_64 image::create_ray_rng() const {
    // Explicit cast from signed int to unsigned seed type to avoid errors
    // (std::mt19937_64::result_type)
    return std::mt19937_64(static_cast<std::mt19937_64::result_type>(ray_rng_seed));
  }

  vector image::generate_background_color(ray const & r) const {
    vector const unit_direction = r.direction().normalized();
    double t                    = 0.5 * (unit_direction.getY() + 1.0);
    t                           = std::clamp(t, 0.0, 1.0);
    return background_light_color * (1.0 - t) + background_dark_color * t;
  }

}  // namespace render

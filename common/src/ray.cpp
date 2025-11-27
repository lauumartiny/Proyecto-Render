#include "ray.hpp"
#include "image.hpp"
#include "point.hpp"
#include "vector.hpp"

#include <random>

namespace render {

  ray generate_camera_ray(image const & img, projection_window const & pw, pixel_coords pixel,
                          std::mt19937_64 & rng) {
    // 1. Random offsets δx, δy ∈ [-0.5, 0.5]
    std::uniform_real_distribution<double> dist(-0.5, 0.5);
    double const delta_x = dist(rng);
    double const delta_y = dist(rng);

    // 2. Compute pixel position Q in projection window
    vector const offset_x = pw.delta_x * (pixel.col + delta_x);
    vector const offset_y = pw.delta_y * (pixel.row + delta_y);
    point const Q         = pw.origin + offset_x + offset_y;

    // 3. Compute ray direction: from camera position to Q
    vector const dir = (Q - img.get_camera_position()).normalized();

    // 4. Return ray
    return {img.get_camera_position(), dir};
  }

}  // namespace render

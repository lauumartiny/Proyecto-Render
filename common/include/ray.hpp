#ifndef RENDER_RAY_HPP
#define RENDER_RAY_HPP

#include "point.hpp"   // Include the point class previously defined
#include "vector.hpp"  // Include the vector class previously defined
#include <random>      // for RNG

namespace render {

  class ray {
  public:
    ray(point const & origin, vector const & direction) : origin_(origin), direction_(direction) { }

    // Accessors
    [[nodiscard]] point const & origin() const { return origin_; }

    [[nodiscard]] vector const & direction() const { return direction_; }

    // Returns a point along the ray at parameter t
    [[nodiscard]] point at(double t) const { return origin_ + (direction_ * t); }

  private:
    point origin_;
    vector direction_;
  };

  class image;
  struct projection_window;

  struct pixel_coords {
    int row;
    int col;
  };

  ray generate_camera_ray(image const & img, projection_window const & pw, pixel_coords pixel,
                          std::mt19937_64 & rng);

}  // namespace render

#endif

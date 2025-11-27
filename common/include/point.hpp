#ifndef RENDER_POINT_HPP
#define RENDER_POINT_HPP
#include "vector.hpp"  // Needed to return a vector

namespace render {

  class point {
  public:
    point(double cx = 0, double cy = 0, double cz = 0) : x{cx}, y{cy}, z{cz} { }

    [[nodiscard]] double getX() const { return x; }

    [[nodiscard]] double getY() const { return y; }

    [[nodiscard]] double getZ() const { return z; }

    [[nodiscard]] double sum() const { return x + y + z; }

    // Subtract from a point another point to return a vector
    [[nodiscard]] vector operator-(point const & p) const { return {x - p.x, y - p.y, z - p.z}; }

    // Add a vector to a point to return a new point
    [[nodiscard]] point operator+(vector const & v) const {
      return {x + v.getX(), y + v.getY(), z + v.getZ()};
    }

    // Subtract a vector from a point to return a new point
    [[nodiscard]] point operator-(vector const & v) const {
      return {x - v.getX(), y - v.getY(), z - v.getZ()};
    }

    // Add a point to a vector to return a vector
    [[nodiscard]] vector operator+(point const & p) const { return {x + p.x, y + p.y, z + p.z}; }

  private:
    double x, y, z;
  };

}  // namespace render

#endif

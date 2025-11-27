#ifndef RENDER_VECTOR_HPP
#define RENDER_VECTOR_HPP

#include <cmath>

namespace render {

  class vector {
  public:
    vector(double cx = 0, double cy = 0, double cz = 0) : x{cx}, y{cy}, z{cz} { }

    [[nodiscard]] double magnitude() const;

    // New functions 28/09
    //  Getters for x, y, z components
    [[nodiscard]] double getX() const { return x; }

    [[nodiscard]] double getY() const { return y; }

    [[nodiscard]] double getZ() const { return z; }

    // Basic arithmetic operations (defined in line for simplicity)
    [[nodiscard]] vector operator+(vector const & v) const { return {x + v.x, y + v.y, z + v.z}; }

    [[nodiscard]] vector operator-(vector const & v) const { return {x - v.x, y - v.y, z - v.z}; }

    [[nodiscard]] vector operator*(double scalar) const {
      return {x * scalar, y * scalar, z * scalar};
    }

    [[nodiscard]] vector operator-() const;

    // Support scalar * vector as well
    friend vector operator*(double scalar, vector const & v) { return v * scalar; }

    [[nodiscard]] vector cross(vector const & v) const;  // Cross product between two vectors
    [[nodiscard]] double dot(vector const & v) const;    // Dot product between two vectors

    [[nodiscard]] vector normalized() const {
      double const mag = magnitude();
      return {x / mag, y / mag, z / mag};
    }  // Return a unit vector in the same direction

    [[nodiscard]] static vector random_in_unit_sphere();
    [[nodiscard]] static vector reflect(vector const & v, vector const & n);
    [[nodiscard]] static vector refract(vector const & uv, vector const & n, double etai_over_etat);

  private:
    double x, y, z;
  };

}  // namespace render

#endif

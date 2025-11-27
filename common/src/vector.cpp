#include "vector.hpp"
#include "utils.hpp"
#include <algorithm>
#include <cmath>

namespace render {

  double vector::magnitude() const {
    return std::sqrt(x * x + y * y + z * z);
  }

  // New functions 28/09
  //  Getters for x, y, z components are defined in the header file
  //  Basic arithmetic operations are defined in the header file
  //  Cross product between two vectors
  vector vector::cross(vector const & v) const {
    return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x};
  }

  // Dot product between two vectors
  double vector::dot(vector const & v) const {
    return x * v.x + y * v.y + z * v.z;
  }

  vector vector::operator-() const {
    return {-x, -y, -z};
  }

  vector vector::random_in_unit_sphere() {
    while (true) {
      auto p = vector(random_double() * 2 - 1, random_double() * 2 - 1, random_double() * 2 - 1);
      if (p.dot(p) < 1) {
        return p;
      }
    }
  }

  // these functions come into use when calculating color contribution in the intersetion
  vector vector::reflect(vector const & v, vector const & n) {
    return v - 2 * v.dot(n) * n;
  }

  vector vector::refract(vector const & uv, vector const & n, double etai_over_etat) {
    auto const cos_theta        = std::min((-uv).dot(n), 1.0);
    vector const r_out_perp     = etai_over_etat * (uv + cos_theta * n);
    vector const r_out_parallel = -std::sqrt(std::abs(1.0 - r_out_perp.dot(r_out_perp))) * n;
    return r_out_perp + r_out_parallel;
  }

}  // namespace render

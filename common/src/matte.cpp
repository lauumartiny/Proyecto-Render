#include "matte.hpp"
#include "hit_record.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include <cmath>

namespace render {

  bool matte::scatter(ray const & /* r_in */, HitRecord const & rec, vector & attenuation,
                      ray & scattered) const {
    // generate a random reflection direction
    vector scatter_direction = rec.normal + vector::random_in_unit_sphere();
    // degenerate case
    // checking if it is too small
    double const epsilon = 1e-8;
    if (std::abs(scatter_direction.getX()) < epsilon and
        std::abs(scatter_direction.getY()) < epsilon and
        std::abs(scatter_direction.getZ()) < epsilon)
    {
      scatter_direction = rec.normal;  // in this case the reflection direction is the normal vector
    }
    // create a new ray travelling in the direction we calculated
    scattered = ray(rec.p, scatter_direction);
    // the ray_color function will multiply this by the color returned from the nest bounce
    attenuation = get_reflectance();  // getting final color
    return true;
  }

}  // namespace render

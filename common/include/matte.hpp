#ifndef RENDER_MATTE_HPP
#define RENDER_MATTE_HPP

#include "hit_record.hpp"
#include "material.hpp"
#include "vector.hpp"

namespace render {

  class matte : public material {
  public:
    matte(std::string n, double r, double g, double b)
        : material(std::move(n)), reflectance{r, g, b} { }

    [[nodiscard]] render::vector get_reflectance() const { return reflectance; }

    bool scatter(ray const & r_in, HitRecord const & rec, vector & attenuation,
                 ray & scattered) const override;

  private:
    render::vector reflectance;  // (R, G, B)
  };

}  // namespace render

#endif

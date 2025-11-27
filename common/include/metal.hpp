#ifndef RENDER_METAL_HPP
#define RENDER_METAL_HPP

#include "hit_record.hpp"
#include "material.hpp"
#include "vector.hpp"

namespace render {

  class metal : public material {
  public:
    // Constructor: material name + reflectance (R,G,B) + diffusion factor
    metal(std::string n, double r, double g, double b, double diffusion)
        : material(std::move(n)), reflectance{r, g, b}, diffusion_factor{diffusion} { }

    [[nodiscard]] render::vector get_reflectance() const { return reflectance; }

    [[nodiscard]] double get_diffusion_factor() const { return diffusion_factor; }

    bool scatter(ray const & r_in, HitRecord const & rec, vector & attenuation,
                 ray & scattered) const override;

  private:
    render::vector reflectance;  // (R, G, B), each in [0,1]
    double diffusion_factor;     // real value
  };

}  // namespace render

#endif

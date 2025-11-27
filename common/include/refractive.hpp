#ifndef RENDER_REFRACTIVE_HPP
#define RENDER_REFRACTIVE_HPP

#include "hit_record.hpp"
#include "material.hpp"

namespace render {

  class refractive : public material {
  public:
    // Constructor: refraction index
    refractive(std::string n, double index) : material(std::move(n)), refraction_index{index} { }

    [[nodiscard]] double get_refraction_index() const { return refraction_index; }

    bool scatter(ray const & r_in, HitRecord const & rec, vector & attenuation,
                 ray & scattered) const override;

  private:
    double refraction_index;  // ratio between incidence/refraction sines
  };

}  // namespace render

#endif

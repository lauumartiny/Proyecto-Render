#ifndef RENDER_MATERIAL_HPP
#define RENDER_MATERIAL_HPP

#include "hit_record.hpp"
#include "ray.hpp"
#include <string>

namespace render {

  // Abstract base class for all materials
  class material {
  public:
    virtual ~material() = default;

    [[nodiscard]] std::string const & get_name() const { return name; }

    material(material const &)             = delete;
    material & operator=(material const &) = delete;
    material(material &&)                  = delete;
    material & operator=(material &&)      = delete;
    //
    virtual bool scatter(ray const & r_in, HitRecord const & rec, vector & attenuation,
                         ray & scattered) const = 0;

  protected:
    // Protected constructor so only derived classes can construct materials
    explicit material(std::string n) : name(std::move(n)) { }

  private:
    // All materials have a name for identification
    std::string name;
  };

}  // namespace render

#endif

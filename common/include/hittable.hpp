#ifndef HITTABLE_HPP
#define HITTABLE_HPP

#include "hit_record.hpp"
#include "ray.hpp"

namespace render {

  class hittable {
  public:
    virtual ~hittable() = default;

    hittable(hittable const &)             = delete;
    hittable & operator=(hittable const &) = delete;
    hittable(hittable &&)                  = delete;
    hittable & operator=(hittable &&)      = delete;

    virtual bool intersect(ray const & r, double t_min, double t_max, HitRecord & rec) const = 0;
  };

}  // namespace render

#endif

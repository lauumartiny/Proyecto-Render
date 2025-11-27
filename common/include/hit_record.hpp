#ifndef HIT_RECORD_HPP
#define HIT_RECORD_HPP

#include "ray.hpp"
#include <memory>

// This is used to store the information of an intersection
// intersection point,normal vectpr, ray lrngth and orientation
namespace render {

  class material;

}

namespace render {

  struct HitRecord {
    point p;  // where the ray hits the object
    vector normal;
    std::shared_ptr<material> material_ptr;
    double t        = 0.0;    // distance to the rays origin
    bool front_face = false;  // hit insside or outside

    // determine the orientation of the normal vector
    void set_face_normal(ray const & r, vector const & outward_normal) {
      front_face = r.direction().dot(outward_normal) < 0;
      normal     = front_face ? outward_normal
                              : -outward_normal;  // change the sign if orientation is inward
    }
  };

}  // namespace render

#endif

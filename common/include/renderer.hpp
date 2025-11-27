#ifndef RENDER_RENDERER_HPP
#define RENDER_RENDERER_HPP

#include "image_buffer.hpp"

namespace render {

  class image;
  template <typename SceneLayout>
  void render_to_buffer(image const & img, SceneLayout const & scn, image_buffer & buffer);

}  // namespace render

#endif  // RENDER_RENDERER_HPP
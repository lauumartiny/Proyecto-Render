#include "image_soa.hpp"
#include "render_app.hpp"

#include "scene_layout.hpp"

int main(int argc, char const * const * argv) {
  return render::run_render_app<render::image_soa, render::scene_soa_layout>(argc, argv,
                                                                            "render-soa");
}
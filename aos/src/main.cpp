#include "image_aos.hpp"
#include "render_app.hpp"

#include "scene_layout.hpp"

int main(int argc, char const * const * argv) {
  return render::run_render_app<render::image_aos, render::scene_aos_layout>(argc, argv,
                                                                            "render-aos");
}
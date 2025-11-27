#ifndef RENDER_APP_HPP
#define RENDER_APP_HPP

#include "config_parser.hpp"
#include "image.hpp"
#include "renderer.hpp"
#include "scene_parser.hpp"
#include "scene_layout.hpp"


#include <cstdint>
#include <cstdlib>
#include <exception>
#include <gsl/span>
#include <iostream>
#include <string>

namespace render {

  template <class Buffer, class SceneLayout>
  int run_render_app(int argc, char const * const * argv, char const * app_name) {
    if (argc != 4) {
      auto const supplied_args = argc > 0 ? argc - 1 : 0;
      std::cerr << "Error: Invalid number of arguments: " << supplied_args << '\n';
      return EXIT_FAILURE;
    }

    try {
      auto const args        = gsl::span(argv, static_cast<std::size_t>(argc));
      auto const config_path = std::string{args[1]};
      auto const scene_path  = std::string{args[2]};
      auto const output_path = std::string{args[3]};

      image const img   = parse_image_config_file(config_path);
      scene const world = parse_scene_file(scene_path);
      SceneLayout const layout = SceneLayout::from_scene(world);

      Buffer buffer(static_cast<std::uint32_t>(img.get_image_width()),
                    static_cast<std::uint32_t>(img.get_image_height()));

      render_to_buffer(img, layout, buffer);
      buffer.write_to_file(output_path);
    } catch (std::exception const & ex) {
      std::cerr << app_name << ": " << ex.what() << '\n';
      return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
  }

}  // namespace render

#endif  // RENDER_APP_HPP

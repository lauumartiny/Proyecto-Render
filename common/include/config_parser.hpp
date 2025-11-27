// Single, minimal public header (previous file had duplicate include-guard blocks causing
// inactive/greyed-out code in editors). Keep only declarations here to avoid heavy includes.
#ifndef RENDER_CONFIG_PARSER_HPP
#define RENDER_CONFIG_PARSER_HPP

#include <istream>
#include <string>

namespace render {

  class image;  // forward declaration

  // Parse an image/render configuration from a text stream.
  image parse_image_config(std::istream & in);

  // Parse from a file path convenience wrapper.
  image parse_image_config_file(std::string const & path);

}  // namespace render

#endif  // RENDER_CONFIG_PARSER_HPP

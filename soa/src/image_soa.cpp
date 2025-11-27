#include "image_soa.hpp"
#include "image_buffer.hpp"
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

namespace render {

  void image_soa::set_pixel(pixel_position pos, pixel_color color) {
    if (pos.row >= h_ or pos.col >= w_) {
      return;  // Ignore out-of-bounds writes
    }
    size_t const index = static_cast<size_t>(pos.row) * w_ + pos.col;
    red_[index]        = color.r;
    green_[index]      = color.g;
    blue_[index]       = color.b;
  }

  void image_soa::write_to_file(std::string const & filename) const {
    std::ofstream out(filename);
    if (!out) {
      throw std::runtime_error("Unable to open output file: " + filename);
    }

    out << "P3\n" << w_ << " " << h_ << "\n255\n";

    for (std::uint32_t row = 0; row < h_; ++row) {
      for (std::uint32_t col = 0; col < w_; ++col) {
        size_t const index = static_cast<size_t>(row) * w_ + col;
        out << static_cast<int>(red_[index]) << ' ' << static_cast<int>(green_[index]) << ' '
            << static_cast<int>(blue_[index]);
        if (col + 1 < w_) {
          out << '\n';
        }
      }
      out << '\n';
    }
  }

}  // namespace render

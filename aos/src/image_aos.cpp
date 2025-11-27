#include "image_aos.hpp"
#include "image_buffer.hpp"
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>

namespace render {

  void image_aos::set_pixel(pixel_position pos, pixel_color color) {
    if (pos.row >= h_ or pos.col >= w_) {
      return;  // Ignore out-of-bounds writes
    }
    size_t const index = static_cast<size_t>(pos.row) * w_ + pos.col;
    pixels_[index]     = color;
  }

  void image_aos::write_to_file(std::string const & filename) const {
    std::ofstream out(filename);
    if (!out) {
      throw std::runtime_error("Unable to open output file: " + filename);
    }

    out << "P3\n" << w_ << " " << h_ << "\n255\n";

    for (std::uint32_t row = 0; row < h_; ++row) {
      for (std::uint32_t col = 0; col < w_; ++col) {
        size_t const index = static_cast<size_t>(row) * w_ + col;
        auto const & pixel = pixels_[index];
        out << static_cast<int>(pixel.r) << ' ' << static_cast<int>(pixel.g) << ' '
            << static_cast<int>(pixel.b);
        if (col + 1 < w_) {
          out << '\n';
        }
      }
      out << '\n';
    }
  }

}  // namespace render

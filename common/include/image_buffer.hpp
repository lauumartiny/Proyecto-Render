#ifndef RENDER_IMAGE_BUFFER_HPP
#define RENDER_IMAGE_BUFFER_HPP

#include <string>
#include <cstdint>

namespace render {

/*
 This class allows different memory layouts (AOS / SOA) to be used
 interchangeably in the rendering process.
 */

struct pixel_position {
    std::uint32_t row;
    std::uint32_t col;
};

struct pixel_color {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
};

class image_buffer {
public:
    // Default constructor explicitly declared to satisfy clang-tidy
    image_buffer() = default;

    virtual ~image_buffer() = default;
    // Prevent copying and moving to avoid slicing and undefined ownership
    image_buffer(const image_buffer&) = delete;
    image_buffer& operator=(const image_buffer&) = delete;
    image_buffer(image_buffer&&) = delete;
    image_buffer& operator=(image_buffer&&) = delete;

    //Sets the RGB color of the pixel at (row, col).
    virtual void set_pixel(pixel_position pos, pixel_color color) = 0;

    //Writes the image buffer to a binary file 
    virtual void write_to_file(const std::string& filename) const = 0;

    // Returns the image width in pixels.
    [[nodiscard]] virtual std::uint32_t width() const = 0;

    //Returns the image height in pixels.
    [[nodiscard]] virtual std::uint32_t height() const = 0;
};

} // namespace render

#endif

#ifndef RENDER_IMAGE_AOS_HPP
#define RENDER_IMAGE_AOS_HPP

#include "image_buffer.hpp"
#include <vector>
#include <cstdint>
#include <string>

namespace render {

class image_aos final : public image_buffer {
public:
    image_aos(std::uint32_t w, std::uint32_t h)
        : w_{w}, h_{h}, pixels_(static_cast<size_t>(w) * h) {}

    void set_pixel(pixel_position pos, pixel_color color) override;

    void write_to_file(const std::string& filename) const override;

    [[nodiscard]] std::uint32_t width() const override { return w_; }
    [[nodiscard]] std::uint32_t height() const override { return h_; }

private:
    std::uint32_t w_;
    std::uint32_t h_;
    std::vector<pixel_color> pixels_;
};

}  // namespace render

#endif

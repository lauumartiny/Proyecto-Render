// Header for the image class that will store the parameters needed to create an image
// To keep the class simple, default values will be handled in the parsing stage
#ifndef RENDER_IMAGE_HPP
#define RENDER_IMAGE_HPP
#include "point.hpp"
#include "vector.hpp"
#include <random>  // for RNG

namespace render {

  class ray;

  // Struct to hold the projection window parameters
  // Stores projection window geometry information
  struct projection_window {
    render::point origin;    // Upper-left pixel center in world coordinates
    render::vector ph;       // Horizontal vector of the projection window
    render::vector pv;       // Vertical vector of the projection window
    render::vector delta_x;  // Step in x per pixel
    render::vector delta_y;  // Step in y per pixel
    double wp{};             // Window width (world units)
    double hp{};             // Window height (world units)
    double df{};
  };

  // Focal distance
  class image {
  public:
    image(int ar_width, int ar_height, int width, double gamma_value, render::point cam_position,
          render::point cam_target, render::vector cam_north, double fov, int spp, int max_depth,
          int material_seed, int ray_seed, render::vector background_dark,
          render::vector background_light)
        : aspect_ratio_width{ar_width}, aspect_ratio_height{ar_height}, image_width{width},
          gamma{gamma_value}, camera_position{cam_position}, camera_target{cam_target},
          camera_north{cam_north}, field_of_view{fov}, samples_per_pixel{spp}, max_depth{max_depth},
          material_rng_seed{material_seed}, ray_rng_seed{ray_seed},
          background_dark_color{background_dark}, background_light_color{background_light} { }

    // Accessors
    [[nodiscard]] int get_aspect_ratio_width() const { return aspect_ratio_width; }

    [[nodiscard]] int get_aspect_ratio_height() const { return aspect_ratio_height; }

    [[nodiscard]] int get_image_width() const { return image_width; }

    [[nodiscard]] int get_image_height() const {
      return image_width * aspect_ratio_height / aspect_ratio_width;
    }

    [[nodiscard]] double get_gamma() const { return gamma; }

    [[nodiscard]] render::point get_camera_position() const { return camera_position; }

    [[nodiscard]] render::point get_camera_target() const { return camera_target; }

    [[nodiscard]] render::vector get_camera_north() const { return camera_north; }

    [[nodiscard]] double get_field_of_view() const { return field_of_view; }

    [[nodiscard]] int get_samples_per_pixel() const { return samples_per_pixel; }

    [[nodiscard]] int get_max_depth() const { return max_depth; }

    [[nodiscard]] int get_material_rng_seed() const { return material_rng_seed; }

    [[nodiscard]] int get_ray_rng_seed() const { return ray_rng_seed; }

    [[nodiscard]] render::vector get_background_dark_color() const { return background_dark_color; }

    [[nodiscard]] render::vector get_background_light_color() const {
      return background_light_color;
    }

    // Get projection window function
    [[nodiscard]] projection_window compute_projection_window() const;

    // For ray tracing, we will need RNGs
    //  Create a 64-bit Mersenne Twister generator seeded with ray_rng_seed
    [[nodiscard]] std::mt19937_64 create_ray_rng() const;

    [[nodiscard]] render::vector generate_background_color(ray const & r) const;

  private:
    int aspect_ratio_width;
    int aspect_ratio_height;
    int image_width;

    double gamma;

    render::point camera_position;
    render::point camera_target;
    render::vector camera_north;
    double field_of_view;

    int samples_per_pixel;
    int max_depth;

    int material_rng_seed;
    int ray_rng_seed;

    render::vector background_dark_color;
    render::vector background_light_color;
  };

}  // namespace render

#endif

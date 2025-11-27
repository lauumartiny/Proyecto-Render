#include "renderer.hpp"

#include "hit_record.hpp"
#include "image.hpp"
#include "image_buffer.hpp"
#include "ray.hpp"
/*#include "scene_parser.hpp"*/
#include "vector.hpp"
#include "scene_layout.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>

namespace render {

  namespace {

    struct HitRange {
      double min;
      double max;
    };

    template <typename SceneLayout>
    struct TraceEnvironment {
      image img;
      SceneLayout scn;
      projection_window window;
      std::mt19937_64 rng;
    };

    struct TraceSettings {
      int samples_per_pixel;
      int max_depth;
    };

    vector hadamard(vector const & a, vector const & b) {
      return {a.getX() * b.getX(), a.getY() * b.getY(), a.getZ() * b.getZ()};
    }
    /* Old implementation not following correctly the SceneLayout abstraction
    bool hit_scene(scene const & scn, ray const & r, HitRange const & range, HitRecord & rec) {
      HitRecord temp_rec;
      bool hit_anything     = false;
      double closest_so_far = range.max;

      for (auto const & sph : scn.spheres) {
        if (sph.intersect(r, range.min, closest_so_far, temp_rec)) {
          hit_anything   = true;
          closest_so_far = temp_rec.t;
          rec            = temp_rec;
        }
      }

      for (auto const & cyl : scn.cylinders) {
        if (cyl.intersect(r, range.min, closest_so_far, temp_rec)) {
          hit_anything   = true;
          closest_so_far = temp_rec.t;
          rec            = temp_rec;
        }
      }

      return hit_anything;
    }
    */
    template <typename SceneLayout>
    vector accumulate_ray_color(ray const & r, TraceEnvironment<SceneLayout> & env, int depth) {
      if (depth <= 0) {
        return {0.0, 0.0, 0.0};
      }

      HitRecord rec;
      HitRange const range{0.001, std::numeric_limits<double>::infinity()};
      if (env.scn.intersect(r, range.min, range.max, rec)) {
        ray scattered({0.0, 0.0, 0.0}, {0.0, 0.0, 0.0});
        vector attenuation{0.0, 0.0, 0.0};
        if (rec.material_ptr and rec.material_ptr->scatter(r, rec, attenuation, scattered)) {
          return hadamard(attenuation, accumulate_ray_color(scattered, env, depth - 1));
        }
        return {0.0, 0.0, 0.0};
      }

      return env.img.generate_background_color(r);
    }

    pixel_color encode_pixel(vector const & color, double gamma) {
      auto encode = [gamma](double channel) {
        double const clamped   = std::clamp(channel, 0.0, 1.0);
        double const corrected = std::pow(clamped, 1.0 / gamma);
        double scaled          = corrected * 255.0 + 0.5;
        scaled                 = std::clamp(scaled, 0.0, 255.0);
        return static_cast<std::uint8_t>(scaled);
      };

      return {encode(color.getX()), encode(color.getY()), encode(color.getZ())};
    }

    projection_window generate_viewpoint(image const & img) {
      return img.compute_projection_window();
    }

    template <typename SceneLayout>
    vector trace_pixel(pixel_coords coords, TraceEnvironment<SceneLayout> & env,
                       TraceSettings const & settings) {
      vector accumulated{0.0, 0.0, 0.0};
      for (int s = 0; s < settings.samples_per_pixel; ++s) {
        ray const camera_ray = generate_camera_ray(env.img, env.window, coords, env.rng);
        accumulated = accumulated + accumulate_ray_color(camera_ray, env, settings.max_depth);
      }
      return accumulated * (1.0 / static_cast<double>(settings.samples_per_pixel));
    }

  }  // namespace

  template <typename SceneLayout>
  void render_to_buffer(image const & img, SceneLayout const & scn, image_buffer & buffer) {
    auto const width  = static_cast<std::uint32_t>(img.get_image_width());
    auto const height = static_cast<std::uint32_t>(img.get_image_height());

    projection_window const pw = generate_viewpoint(img);  // Stage 1: viewpoint generation
    std::mt19937_64 const rng  = img.create_ray_rng();     // seeded RNG for ray jittering

    int const samples_per_pixel = img.get_samples_per_pixel();
    int const max_depth         = img.get_max_depth();
    TraceEnvironment<SceneLayout> trace_env{img, scn, pw, rng};
    TraceSettings const trace_settings{samples_per_pixel, max_depth};

    for (std::uint32_t row = 0; row < height; ++row) {
      for (std::uint32_t col = 0; col < width; ++col) {
        pixel_coords const coords{static_cast<int>(row), static_cast<int>(col)};

        // Stage 2 + 3: ray tracing and color contribution accumulation
        vector const radiance = trace_pixel(coords, trace_env, trace_settings);
        buffer.set_pixel({row, col}, encode_pixel(radiance, img.get_gamma()));
      }
    }
  }
  template void render_to_buffer(image const &, scene_aos_layout const &, image_buffer &);
  template void render_to_buffer(image const &, scene_soa_layout const &, image_buffer &);
}  // namespace render

#include "config_parser.hpp"
#include "image.hpp"
#include "point.hpp"
#include "vector.hpp"

#include <cctype>
#include <cstddef>
#include <fstream>
#include <ios>
#include <iosfwd>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace render {

  namespace {

    // Valores por defecto (enunciado)
    struct defaults {
      static constexpr int ar_w          = 16;
      static constexpr int ar_h          = 9;
      static constexpr int img_w         = 1'920;
      static constexpr double gamma      = 2.2;
      static constexpr double fov        = 90.0;
      static constexpr int spp           = 20;
      static constexpr int max_depth     = 5;
      static constexpr int material_seed = 13;
      static constexpr int ray_seed      = 19;
    };

    struct state {
      // configuración acumulada (último valor prevalece)
      mutable int ar_w     = defaults::ar_w;
      mutable int ar_h     = defaults::ar_h;
      mutable int img_w    = defaults::img_w;
      mutable double gamma = defaults::gamma;

      mutable point cam_pos{0.0, 0.0, -10.0};
      mutable point cam_tgt{0.0, 0.0, 0.0};
      mutable vector cam_north{0.0, 1.0, 0.0};
      mutable double fov = defaults::fov;

      mutable int spp       = defaults::spp;
      mutable int max_depth = defaults::max_depth;

      mutable int material_seed = defaults::material_seed;
      mutable int ray_seed      = defaults::ray_seed;

      mutable vector bg_dark{0.25, 0.5, 1.0};
      mutable vector bg_light{1.0, 1.0, 1.0};
    };

    inline std::string trim(std::string const & s) {
      size_t b = 0;
      while (b < s.size() and std::isspace(static_cast<unsigned char>(s[b])) != 0) {
        ++b;
      }
      size_t e = s.size();
      while (e > b and std::isspace(static_cast<unsigned char>(s[e - 1])) != 0) {
        --e;
      }
      return s.substr(b, e - b);
    }

    inline std::string ensure_colon(std::string k) {
      if (k.empty() or k.back() == ':') {
        return k;
      }
      k.push_back(':');
      return k;
    }

    inline bool has_extra_tokens(std::istringstream & iss, std::string & extra_out) {
      std::streampos const pos = iss.tellg();
      std::string rest;
      std::getline(iss, rest);
      rest = trim(rest);
      if (!rest.empty()) {
        extra_out = rest;
        return true;
      }
      iss.clear();
      iss.seekg(pos);
      return false;
    }

    [[noreturn]] inline void throw_invalid(std::string const & key, std::string const & raw) {
      throw std::runtime_error(
          "Error: Invalid value for key: [" + key + "]\nLine: \"" + raw + "\"");
    }

    inline void expect_no_extra(std::istringstream & ls, std::string const & key,
                                std::string const & raw) {
      std::string extra;
      if (has_extra_tokens(ls, extra)) {
        throw std::runtime_error("Error: Extra data after configuration value for key: [" +
                                 key +
                                 "]\nExtra: \"" +
                                 extra +
                                 "\"\nLine: \"" +
                                 raw +
                                 "\"");
      }
    }

    inline int read_int(std::istringstream & ls, std::string const & key, std::string const & raw) {
      int v{};
      if (!(ls >> v)) {
        throw_invalid(key, raw);
      }
      expect_no_extra(ls, key, raw);
      return v;
    }

    inline double read_double(std::istringstream & ls, std::string const & key,
                              std::string const & raw) {
      double v{};
      if (!(ls >> v)) {
        throw_invalid(key, raw);
      }
      expect_no_extra(ls, key, raw);
      return v;
    }

    inline point read_point3(std::istringstream & ls, std::string const & key,
                             std::string const & raw) {
      double x{}, y{}, z{};
      if (!(ls >> x >> y >> z)) {
        throw_invalid(key, raw);
      }
      expect_no_extra(ls, key, raw);
      return point{x, y, z};
    }

    inline vector read_vector3(std::istringstream & ls, std::string const & key,
                               std::string const & raw) {
      double x{}, y{}, z{};
      if (!(ls >> x >> y >> z)) {
        throw_invalid(key, raw);
      }
      expect_no_extra(ls, key, raw);
      return vector{x, y, z};
    }

    inline void require_positive_int(int v, std::string const & key, std::string const & line) {
      if (v <= 0) {
        throw std::runtime_error(
            "Error: Invalid value for key: [" + key + "]\nLine: \"" + line + "\"");
      }
    }

    inline void require_fov_range(double f, std::string const & key, std::string const & line) {
      if (f <= 0.0 or f >= 180.0) {
        throw std::runtime_error(
            "Error: Invalid value for key: [" + key + "]\nLine: \"" + line + "\"");
      }
    }

    inline void require_unit_interval(double v, std::string const & key, std::string const & line) {
      if (v < 0.0 or v > 1.0) {
        throw std::runtime_error(
            "Error: Invalid value for key: [" + key + "]\nLine: \"" + line + "\"");
      }
    }

    // ==== handlers por clave ====
    using Handler = void (*)(std::istringstream &, std::string const &, state const &);

    void h_aspect_ratio(std::istringstream & ls, std::string const & raw, state const & st) {
      int w{}, h{};
      if (!(ls >> w >> h)) {
        throw_invalid("aspect_ratio:", raw);
      }
      expect_no_extra(ls, "aspect_ratio:", raw);
      require_positive_int(w, "aspect_ratio:", raw);
      require_positive_int(h, "aspect_ratio:", raw);
      st.ar_w = w;
      st.ar_h = h;
    }

    void h_image_width(std::istringstream & ls, std::string const & raw, state const & st) {
      int const w = read_int(ls, "image_width:", raw);
      require_positive_int(w, "image_width:", raw);
      st.img_w = w;
    }

    void h_gamma(std::istringstream & ls, std::string const & raw, state const & st) {
      st.gamma = read_double(ls, "gamma:", raw);
    }

    void h_cam_pos(std::istringstream & ls, std::string const & raw, state const & st) {
      st.cam_pos = read_point3(ls, "camera_position:", raw);
    }

    void h_cam_tgt(std::istringstream & ls, std::string const & raw, state const & st) {
      st.cam_tgt = read_point3(ls, "camera_target:", raw);
    }

    void h_cam_north(std::istringstream & ls, std::string const & raw, state const & st) {
      st.cam_north = read_vector3(ls, "camera_north:", raw);
    }

    void h_fov(std::istringstream & ls, std::string const & raw, state const & st) {
      double const f = read_double(ls, "field_of_view:", raw);
      require_fov_range(f, "field_of_view:", raw);
      st.fov = f;
    }

    void h_spp(std::istringstream & ls, std::string const & raw, state const & st) {
      int const v = read_int(ls, "samples_per_pixel:", raw);
      require_positive_int(v, "samples_per_pixel:", raw);
      st.spp = v;
    }

    void h_max_depth(std::istringstream & ls, std::string const & raw, state const & st) {
      int const v = read_int(ls, "max_depth:", raw);
      require_positive_int(v, "max_depth:", raw);
      st.max_depth = v;
    }

    void h_mat_seed(std::istringstream & ls, std::string const & raw, state const & st) {
      int const v = read_int(ls, "material_rng_seed:", raw);
      require_positive_int(v, "material_rng_seed:", raw);
      st.material_seed = v;
    }

    void h_ray_seed(std::istringstream & ls, std::string const & raw, state const & st) {
      int const v = read_int(ls, "ray_rng_seed:", raw);
      require_positive_int(v, "ray_rng_seed:", raw);
      st.ray_seed = v;
    }

    void h_bg_dark(std::istringstream & ls, std::string const & raw, state const & st) {
      vector const c = read_vector3(ls, "background_dark_color:", raw);
      require_unit_interval(c.getX(), "background_dark_color:", raw);
      require_unit_interval(c.getY(), "background_dark_color:", raw);
      require_unit_interval(c.getZ(), "background_dark_color:", raw);
      st.bg_dark = c;
    }

    void h_bg_light(std::istringstream & ls, std::string const & raw, state const & st) {
      vector const c = read_vector3(ls, "background_light_color:", raw);
      require_unit_interval(c.getX(), "background_light_color:", raw);
      require_unit_interval(c.getY(), "background_light_color:", raw);
      require_unit_interval(c.getZ(), "background_light_color:", raw);
      st.bg_light = c;
    }

    // Mapa de dispatch (estático)
    inline std::unordered_map<std::string, Handler> const & handlers() {
      static std::unordered_map<std::string, Handler> const H{
        {          "aspect_ratio:", h_aspect_ratio},
        {           "image_width:",  h_image_width},
        {                 "gamma:",        h_gamma},
        {       "camera_position:",      h_cam_pos},
        {         "camera_target:",      h_cam_tgt},
        {          "camera_north:",    h_cam_north},
        {         "field_of_view:",          h_fov},
        {     "samples_per_pixel:",          h_spp},
        {             "max_depth:",    h_max_depth},
        {     "material_rng_seed:",     h_mat_seed},
        {          "ray_rng_seed:",     h_ray_seed},
        { "background_dark_color:",      h_bg_dark},
        {"background_light_color:",     h_bg_light},
      };
      return H;
    }

  }  // namespace

  image parse_image_config(std::istream & in) {
    state const st;
    auto const & H = handlers();

    std::string line;
    while (std::getline(in, line)) {
      std::string const raw = trim(line);
      if (raw.empty()) {
        continue;
      }

      std::istringstream ls(raw);
      std::string key;
      if (!(ls >> key)) {
        continue;
      }

      if (key.back() != ':') {
        throw std::runtime_error("Error: Unknown configuration key: [" + ensure_colon(key) + "]");
      }

      if (!H.contains(key)) {
        throw std::runtime_error("Error: Unknown configuration key: [" + key + "]");
      }

      H.at(key)(ls, raw, st);  // delega en el handler
    }

    return {st.ar_w, st.ar_h, st.img_w,     st.gamma,         st.cam_pos,  st.cam_tgt, st.cam_north,
            st.fov,  st.spp,  st.max_depth, st.material_seed, st.ray_seed, st.bg_dark, st.bg_light};
  }

  image parse_image_config_file(std::string const & path) {
    std::ifstream f(path);
    if (!f) {
      throw std::runtime_error("Error: cannot open configuration file: " + path);
    }
    return parse_image_config(f);
  }

}  // namespace render

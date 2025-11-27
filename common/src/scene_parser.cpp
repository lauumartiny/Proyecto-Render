#include "scene_parser.hpp"

#include <cctype>
#include <charconv>
#include <cstddef>
#include <fstream>
#include <istream>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "cylinder.hpp"
#include "material.hpp"
#include "matte.hpp"
#include "metal.hpp"
#include "refractive.hpp"
#include "sphere.hpp"

namespace render {

  namespace {  // helpers con linkage interno

    using MatMap = std::unordered_map<std::string, std::shared_ptr<material>>;
    using SphVec = std::vector<sphere>;
    using CylVec = std::vector<cylinder>;

    inline std::string trim_copy(std::string_view sv) {
      auto const is_space = [](unsigned char ch) { return std::isspace(ch) != 0; };
      size_t first        = 0U;
      while (first < sv.size() and is_space(static_cast<unsigned char>(sv[first]))) {
        ++first;
      }
      size_t last = sv.size();
      while (last > first and is_space(static_cast<unsigned char>(sv[last - 1U]))) {
        --last;
      }
      return std::string{sv.substr(first, last - first)};
    }

    template <class T> std::optional<T> parse_number(std::string_view tok) {
      T out{};
      auto const * begin = tok.data();
      auto const * end   = tok.data() + tok.size();
      if constexpr (std::is_integral_v<T>) {
        std::from_chars_result r = std::from_chars(begin, end, out);
        if (r.ec == std::errc{} and r.ptr == end) {
          return out;
        }
        return std::nullopt;
      } else {
        // Avoid vexing-parse by using brace initialization
        std::istringstream iss{std::string(tok)};
        iss >> out;
        if (iss and iss.peek() == std::char_traits<char>::eof()) {
          return out;
        }
        return std::nullopt;
      }
    }

    [[noreturn]] void throw_unknown_entity(std::string const & label) {
      throw std::runtime_error("Error: Unknown scene entity: " + label);
    }

    [[noreturn]] void throw_extra_data(std::string const & label, std::string const & extra,
                                       std::string const & line) {
      std::ostringstream oss;
      oss << "Error: Extra data after configuration value for key: [" << label << "]\n"
          << "Extra: \"" << extra << "\"\n"
          << "Line: \"" << line << '"';
      throw std::runtime_error(oss.str());
    }

    [[noreturn]] void throw_invalid_params(std::string const & what, std::string const & line) {
      std::ostringstream oss;
      oss << "Error: Invalid " << what << " parameters\n"
          << "Line: \"" << line << '"';
      throw std::runtime_error(oss.str());
    }

    [[noreturn]] void throw_material_exists(std::string const & name, std::string const & line) {
      std::ostringstream oss;
      oss << "Error: Material with name [" << name << "] already exists\n"
          << "Line: \"" << line << '"';
      throw std::runtime_error(oss.str());
    }

    [[noreturn]] void throw_material_not_found(std::string const & name, std::string const & line) {
      std::ostringstream oss;
      oss << "Error: Material not found: [" << name << "]\n"
          << "Line: \"" << line << '"';
      throw std::runtime_error(oss.str());
    }

    template <class T>
    T require_number(std::istringstream & iss, std::string const & err_what,
                     std::string const & original_line) {
      std::string tok;
      if (!(iss >> tok)) {
        throw_invalid_params(err_what, original_line);
      }
      auto val = parse_number<T>(tok);
      if (!val.has_value()) {
        throw_invalid_params(err_what, original_line);
      }
      return *val;
    }

    inline void ensure_radius_positive(double r, std::string const & err_what,
                                       std::string const & line) {
      if (r <= 0.0) {
        throw_invalid_params(err_what, line);
      }
    }

    // --- MATTE ---
    struct MatteParams {
      std::string name;
      double r{};
      double g{};
      double b{};
    };

    MatteParams read_matte_params(std::istringstream & iss, std::string const & line,
                                  std::string const & label) {
      MatteParams p;
      if (!(iss >> p.name)) {
        throw_invalid_params("material", line);
      }
      p.r = require_number<double>(iss, "matte material", line);
      p.g = require_number<double>(iss, "matte material", line);
      p.b = require_number<double>(iss, "matte material", line);
      std::string extra;
      if (iss >> extra) {
        throw_extra_data(label, extra, line);
      }
      return p;
    }

    void emit_matte(MatMap & mats, MatteParams const & p, std::string const & line) {
      if (mats.contains(p.name)) {
        throw_material_exists(p.name, line);
      }
      mats.emplace(p.name, std::make_shared<matte>(p.name, p.r, p.g, p.b));
    }

    // --- METAL ---
    struct MetalParams {
      std::string name;
      double r{};
      double g{};
      double b{};
      double diffusion{};
    };

    MetalParams read_metal_params(std::istringstream & iss, std::string const & line,
                                  std::string const & label) {
      MetalParams p;
      if (!(iss >> p.name)) {
        throw_invalid_params("material", line);
      }
      p.r         = require_number<double>(iss, "metal material", line);
      p.g         = require_number<double>(iss, "metal material", line);
      p.b         = require_number<double>(iss, "metal material", line);
      p.diffusion = require_number<double>(iss, "metal material", line);
      std::string extra;
      if (iss >> extra) {
        throw_extra_data(label, extra, line);
      }
      return p;
    }

    void emit_metal(MatMap & mats, MetalParams const & p, std::string const & line) {
      if (mats.contains(p.name)) {
        throw_material_exists(p.name, line);
      }
      mats.emplace(p.name, std::make_shared<metal>(p.name, p.r, p.g, p.b, p.diffusion));
    }

    // --- REFRACTIVE ---
    struct RefrParams {
      std::string name;
      double eta{};
    };

    RefrParams read_refr_params(std::istringstream & iss, std::string const & line,
                                std::string const & label) {
      RefrParams p;
      if (!(iss >> p.name)) {
        throw_invalid_params("material", line);
      }
      p.eta = require_number<double>(iss, "refractive material", line);
      std::string extra;
      if (iss >> extra) {
        throw_extra_data(label, extra, line);
      }
      return p;
    }

    void emit_refr(MatMap & mats, RefrParams const & p, std::string const & line) {
      if (mats.contains(p.name)) {
        throw_material_exists(p.name, line);
      }
      mats.emplace(p.name, std::make_shared<refractive>(p.name, p.eta));
    }

    // --- SPHERE ---
    struct SphereParams {
      double cx{}, cy{}, cz{}, r{};
      std::string mname;
    };

    SphereParams read_sphere_params(std::istringstream & iss, std::string const & line,
                                    std::string const & label) {
      SphereParams p;
      p.cx = require_number<double>(iss, "sphere", line);
      p.cy = require_number<double>(iss, "sphere", line);
      p.cz = require_number<double>(iss, "sphere", line);
      p.r  = require_number<double>(iss, "sphere", line);
      ensure_radius_positive(p.r, "sphere", line);
      if (!(iss >> p.mname)) {
        throw_invalid_params("sphere", line);
      }
      std::string extra;
      if (iss >> extra) {
        throw_extra_data(label, extra, line);
      }
      return p;
    }

    void emit_sphere(MatMap const & mats, SphVec & out, SphereParams const & p,
                     std::string const & line) {
      auto it = mats.find(p.mname);
      if (it == mats.end()) {
        throw_material_not_found(p.mname, line);
      }
      out.emplace_back(p.cx, p.cy, p.cz, p.r, it->second);
    }

    // --- CYLINDER ---
    struct CylParams {
      double cx{}, cy{}, cz{}, r{}, ax{}, ay{}, az{};
      std::string mname;
    };

    CylParams read_cylinder_params(std::istringstream & iss, std::string const & line,
                                   std::string const & label) {
      CylParams p;
      p.cx = require_number<double>(iss, "cylinder", line);
      p.cy = require_number<double>(iss, "cylinder", line);
      p.cz = require_number<double>(iss, "cylinder", line);
      p.r  = require_number<double>(iss, "cylinder", line);
      ensure_radius_positive(p.r, "cylinder", line);
      p.ax = require_number<double>(iss, "cylinder", line);
      p.ay = require_number<double>(iss, "cylinder", line);
      p.az = require_number<double>(iss, "cylinder", line);
      if (!(iss >> p.mname)) {
        throw_invalid_params("cylinder", line);
      }
      std::string extra;
      if (iss >> extra) {
        throw_extra_data(label, extra, line);
      }
      return p;
    }

    void emit_cylinder(MatMap const & mats, CylVec & out, CylParams const & p,
                       std::string const & line) {
      auto it = mats.find(p.mname);
      if (it == mats.end()) {
        throw_material_not_found(p.mname, line);
      }
      out.emplace_back(p.cx, p.cy, p.cz, p.r, p.ax, p.ay, p.az, it->second);
    }

    void handle_material_line(std::string const & label, std::istringstream & iss,
                              std::string const & line, MatMap & materials) {
      if (label == "matte:") {
        auto p = read_matte_params(iss, line, label);
        emit_matte(materials, p, line);
        return;
      }
      if (label == "metal:") {
        auto p = read_metal_params(iss, line, label);
        emit_metal(materials, p, line);
        return;
      }
      if (label == "refractive:") {
        auto p = read_refr_params(iss, line, label);
        emit_refr(materials, p, line);
        return;
      }
      throw_unknown_entity(label);
    }

    void handle_sphere_line(std::istringstream & iss, std::string const & line,
                            MatMap const & materials, SphVec & spheres) {
      auto p = read_sphere_params(iss, line, "sphere:");
      emit_sphere(materials, spheres, p, line);
    }

    void handle_cylinder_line(std::istringstream & iss, std::string const & line,
                              MatMap const & materials, CylVec & cylinders) {
      auto p = read_cylinder_params(iss, line, "cylinder:");
      emit_cylinder(materials, cylinders, p, line);
    }

    void process_scene_line(std::string const & line, MatMap & materials, SphVec & spheres,
                            CylVec & cylinders) {
      std::istringstream iss(line);

      std::string label;
      if (!(iss >> label)) {
        return;
      }  // línea vacía tras trim
      if (!label.empty() and label.back() != ':') {
        throw_unknown_entity(label);
      }

      if (label == "matte:" or label == "metal:" or label == "refractive:") {
        handle_material_line(label, iss, line, materials);
        return;
      }
      if (label == "sphere:") {
        handle_sphere_line(iss, line, materials, spheres);
        return;
      }
      if (label == "cylinder:") {
        handle_cylinder_line(iss, line, materials, cylinders);
        return;
      }
      throw_unknown_entity(label);
    }

    template <class S>
    concept HasMaterialsMember = requires(S s) { s.materials; };

    template <class S>
    concept HasSpheresMember = requires(S s) { s.spheres; };

    template <class S>
    concept HasCylindersMember = requires(S s) { s.cylinders; };

    template <class S> void move_materials_if_present(S & scn, MatMap && mats) {
      if constexpr (HasMaterialsMember<S>) {
        scn.materials = std::move(mats);
      } else {
        [[maybe_unused]] auto sink = std::move(mats);
      }
    }

    template <class S> void move_spheres_if_present(S & scn, SphVec && sphs) {
      if constexpr (HasSpheresMember<S>) {
        scn.spheres = std::move(sphs);
      } else {
        [[maybe_unused]] auto sink = std::move(sphs);
      }
    }

    template <class S> void move_cylinders_if_present(S & scn, CylVec && cyls) {
      if constexpr (HasCylindersMember<S>) {
        scn.cylinders = std::move(cyls);
      } else {
        [[maybe_unused]] auto sink = std::move(cyls);
      }
    }

  }  // namespace

  scene parse_scene_stream(std::istream & in) {
    scene scn;
    MatMap materials;
    SphVec spheres;
    CylVec cylinders;

    std::string raw_line;
    while (std::getline(in, raw_line)) {
      std::string const line = trim_copy(raw_line);
      if (line.empty()) {
        continue;
      }
      process_scene_line(line, materials, spheres, cylinders);
    }

    move_materials_if_present(scn, std::move(materials));
    move_spheres_if_present(scn, std::move(spheres));
    move_cylinders_if_present(scn, std::move(cylinders));
    return scn;
  }

  scene parse_scene_file(std::string const & path) {
    std::ifstream in(path);
    if (!in) {
      throw std::runtime_error("Error: cannot open scene file: " + path);
    }
    return parse_scene_stream(in);
  }

}  // namespace render

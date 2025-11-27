#ifndef RENDER_SCENE_PARSER_HPP
#define RENDER_SCENE_PARSER_HPP

#include <iosfwd>         // std::istream (forward)
#include <memory>         // std::shared_ptr
#include <string>         // std::string
#include <unordered_map>  // std::unordered_map
#include <vector>         // std::vector

#include "cylinder.hpp"
#include "sphere.hpp"

namespace render {

  // Adelanto: no necesitamos incluir material.hpp, basta con el forward.
  class material;

  /**
   * @brief Estructura de escena: materiales por nombre y listas de objetos.
   */
  struct scene {
    std::unordered_map<std::string, std::shared_ptr<material>> materials;
    std::vector<sphere> spheres;
    std::vector<cylinder> cylinders;
  };

  /**
   * @brief Parsea una escena desde un flujo de entrada (texto).
   * @throws std::runtime_error si el formato no es correcto.
   */
  scene parse_scene_stream(std::istream & in);

  /**
   * @brief Parsea una escena desde un fichero.
   * @throws std::runtime_error si no se puede abrir el fichero o el formato no es correcto.
   */
  scene parse_scene_file(std::string const & path);

}  // namespace render

#endif  // RENDER_SCENE_PARSER_HPP

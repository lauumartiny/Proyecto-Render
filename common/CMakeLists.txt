add_library(common STATIC)

target_sources(common 
    PRIVATE 
        src/vector.cpp
        src/image.cpp
        src/ray.cpp
        src/matte.cpp
        src/metal.cpp
        src/refractive.cpp
        src/cylinder.cpp
        src/sphere.cpp
        src/config_parser.cpp
        src/scene_layout.cpp
        src/scene_parser.cpp
        src/renderer.cpp
        )

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL)

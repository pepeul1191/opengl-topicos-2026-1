cmake_minimum_required(VERSION 3.10)
project(OpenGLSphere)

cmake_policy(SET CMP0072 NEW)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontrar OpenGL
find_package(OpenGL REQUIRED)

# Usar pkg-config para GLFW
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)

# Encontrar SOIL
find_library(SOIL_LIBRARY NAMES SOIL REQUIRED)

# Incluir directorios - SOLO GLAD
include_directories(include)
include_directories(lib/glad/include)
include_directories(${OPENGL_INCLUDE_DIRS})
include_directories(${GLFW_INCLUDE_DIRS})

# Archivos fuente
set(SOURCES
    src/main.cpp
    src/Sphere.cpp
    src/Cube.cpp
    src/Pyramid.cpp
    src/TextureLoader.cpp
    lib/glad/src/glad.c
)

# Crear ejecutable
add_executable(sphere ${SOURCES})

# Enlazar librerías
target_link_libraries(sphere
    ${OPENGL_LIBRARIES}
    ${GLFW_LIBRARIES}
    ${SOIL_LIBRARY}
    m
    dl
)

message(STATUS "Project configured successfully!")
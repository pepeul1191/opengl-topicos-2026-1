cmake_minimum_required(VERSION 3.10)
project(TorturaLogo)

# Configurar C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontrar GLFW
find_package(glfw3 REQUIRED)

# Incluir directorios
include_directories(include)
include_directories(${GLFW_INCLUDE_DIRS})

# Archivos fuente
set(SOURCES
    src/main.cpp
    src/Tortuga.cpp
)

# Crear ejecutable
add_executable(tortuga ${SOURCES})

# Enlazar librerías
target_link_libraries(tortuga ${GLFW_LIBRARIES} m)

# En Windows, también necesitas OpenGL
if(WIN32)
    target_link_libraries(tortuga opengl32)
endif()
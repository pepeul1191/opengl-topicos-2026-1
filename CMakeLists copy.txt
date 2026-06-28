cmake_minimum_required(VERSION 3.10)
project(TorturaLogo)

set(CMAKE_CXX_STANDARD 11)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include_directories(
    include
    lib/glad/include
)

set(SOURCES
    src/main.cpp
    src/Tortuga.cpp
    lib/glad/src/glad.c
)

add_executable(tortuga ${SOURCES})

target_link_libraries(
    tortuga
    glfw
    OpenGL::GL
    dl
)
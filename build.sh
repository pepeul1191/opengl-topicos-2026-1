#!/bin/bash
echo "=== Building Sphere ==="

g++ -o sphere \
    src/main.cpp \
    src/Sphere.cpp \
    src/TextureLoader.cpp \
    lib/glad/src/glad.c \
    -Iinclude \
    -Ilib/glad/include \
    -lglfw3 -lGL -lSOIL -lm -ldl \
    -lX11 -lXrandr -lXi -lXcursor -lXinerama -lpthread

if [ $? -eq 0 ]; then
    echo "✓ Build successful!"
    echo "Running sphere..."
    ./sphere
else
    echo "✗ Build failed"
fi
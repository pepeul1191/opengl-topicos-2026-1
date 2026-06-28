# OpenGL

Instalar dependencias:

    $  sudo apt update
    $  sudo apt install build-essential gdb cmake libglfw3-dev libgl1-mesa-dev clangd libglu1-mesa-dev

En VSCode:

    Ctrl + Shift + B

En la terminal, en la raiz del proyecto:

    $ ./app

O también:

    $ g++ main.cpp -o main -lglfw -lGL -lGLU -lX11 -lpthread -ldl
    $ ./main

# Instalar GLEW

    $ sudo apt-get update
    $ sudo apt-get install libglew-dev libglfw3-dev libsoil-dev libgl1-mesa-dev libglm-dev
    $ sudo apt-get install build-essential libglfw3-dev libglew-dev libglm-dev libstb-dev libgl1-mesa-dev
    $ g++ -o sphere sphere.cpp -lglfw -lGLEW -lGL -lSOIL
    $ ./sphere

https://learnopengl.com/Advanced-OpenGL/Cubemaps
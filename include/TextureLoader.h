#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <glad/glad.h>  // ← Cambiar a GLAD
#include <string>

class TextureLoader {
public:
    static unsigned int loadEquirectangularCubemap(const std::string& imagePath);
    static unsigned int createProceduralCubemap();
    static unsigned int loadShader(const char* vertexSource, const char* fragmentSource);
};

#endif // TEXTURE_LOADER_H
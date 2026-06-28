#include "TextureLoader.h"
#include <glad/glad.h>  // ← Cambiar a GLAD
#include <SOIL/SOIL.h>
#include <glm/glm.hpp>
#include <iostream>
#include <cmath>

unsigned int TextureLoader::loadEquirectangularCubemap(const std::string& imagePath) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    
    int width, height;
    unsigned char* data = SOIL_load_image(imagePath.c_str(), &width, &height, 0, SOIL_LOAD_RGB);
    
    if (!data) {
        std::cout << "✗ Failed to load image: " << imagePath << std::endl;
        std::cout << "  SOIL error: " << SOIL_last_result() << std::endl;
        return 0;
    }
    
    std::cout << "✓ Loaded image: " << width << "x" << height << std::endl;
    
    int faceSize = 1024;
    
    glm::vec3 faceDirections[6] = {
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(-1.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, -1.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(0.0f, 0.0f, -1.0f)
    };
    
    glm::vec3 up[6] = {
        glm::vec3(0.0f, -1.0f, 0.0f),
        glm::vec3(0.0f, -1.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.0f, -1.0f, 0.0f),
        glm::vec3(0.0f, -1.0f, 0.0f)
    };
    
    glm::vec3 right[6] = {
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(-1.0f, 0.0f, 0.0f)
    };
    
    for (int face = 0; face < 6; face++) {
        unsigned char* faceData = new unsigned char[faceSize * faceSize * 3];
        
        for (int y = 0; y < faceSize; y++) {
            for (int x = 0; x < faceSize; x++) {
                float u = (2.0f * (x + 0.5f) / faceSize) - 1.0f;
                float v = (2.0f * (y + 0.5f) / faceSize) - 1.0f;
                
                glm::vec3 dir = faceDirections[face] * 1.0f + 
                               right[face] * u + 
                               up[face] * v;
                dir = glm::normalize(dir);
                
                float theta = atan2(dir.x, dir.z);
                float phi = asin(dir.y);
                
                float uImg = (theta + M_PI) / (2.0f * M_PI);
                float vImg = (phi + M_PI / 2.0f) / M_PI;
                
                int px = (int)(uImg * width) % width;
                int py = (int)(vImg * height) % height;
                
                int idx = (py * width + px) * 3;
                int dstIdx = (y * faceSize + x) * 3;
                
                faceData[dstIdx + 0] = data[idx + 0];
                faceData[dstIdx + 1] = data[idx + 1];
                faceData[dstIdx + 2] = data[idx + 2];
            }
        }
        
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGB, 
                     faceSize, faceSize, 0, GL_RGB, GL_UNSIGNED_BYTE, faceData);
        
        delete[] faceData;
    }
    
    SOIL_free_image_data(data);
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    
    return textureID;
}

unsigned int TextureLoader::createProceduralCubemap() {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    
    unsigned char colors[6][3] = {
        {255, 50, 50},
        {50, 255, 50},
        {50, 50, 255},
        {255, 255, 50},
        {255, 50, 255},
        {50, 255, 255}
    };
    
    int size = 64;
    unsigned char* data = new unsigned char[size * size * 3];
    
    for (int face = 0; face < 6; face++) {
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                int idx = (y * size + x) * 3;
                bool checker = ((x / 8) + (y / 8)) % 2 == 0;
                if (checker) {
                    data[idx + 0] = colors[face][0];
                    data[idx + 1] = colors[face][1];
                    data[idx + 2] = colors[face][2];
                } else {
                    data[idx + 0] = colors[face][0] / 2;
                    data[idx + 1] = colors[face][1] / 2;
                    data[idx + 2] = colors[face][2] / 2;
                }
            }
        }
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    }
    
    delete[] data;
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    
    return textureID;
}

unsigned int TextureLoader::loadShader(const char* vertexSource, const char* fragmentSource) {
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, NULL);
    glCompileShader(vertexShader);
    
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
    glCompileShader(fragmentShader);
    
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    return shaderProgram;
}
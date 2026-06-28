#ifndef PYRAMID_H
#define PYRAMID_H

#include <glad/glad.h>
#include <vector>

class Pyramid {
public:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    unsigned int VAO, VBO, EBO;
    
    Pyramid();
    ~Pyramid();
    
    void draw();
    void cleanup();
    
private:
    void setupBuffers();
};

#endif // PYRAMID_H

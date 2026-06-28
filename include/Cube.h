#ifndef CUBE_H
#define CUBE_H

#include <glad/glad.h>
#include <vector>

class Cube {
public:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    unsigned int VAO, VBO, EBO;
    
    Cube();
    ~Cube();
    
    void draw();
    void cleanup();
    
private:
    void setupBuffers();
};

#endif // CUBE_H
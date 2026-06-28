#include "Pyramid.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Pyramid::Pyramid() {
    // Vértices de una pirámide con normales por cara
    // Cada cara tiene sus propias normales (smooth shading)
    float pyramidVertices[] = {
        // Cara frontal (Z = 0.5) - Normal apunta hacia Z positivo
        -0.5f, -0.5f,  0.5f,  0.0f, -0.707f, 0.707f,
         0.5f, -0.5f,  0.5f,  0.0f, -0.707f, 0.707f,
         0.0f,  0.5f,  0.0f,  0.0f, -0.707f, 0.707f,
        
        // Cara trasera (Z = -0.5) - Normal apunta hacia Z negativo
        -0.5f, -0.5f, -0.5f,  0.0f, -0.707f, -0.707f,
         0.5f, -0.5f, -0.5f,  0.0f, -0.707f, -0.707f,
         0.0f,  0.5f,  0.0f,  0.0f, -0.707f, -0.707f,
        
        // Cara derecha (X = 0.5) - Normal apunta hacia X positivo
         0.5f, -0.5f, -0.5f,  0.707f, -0.707f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.707f, -0.707f, 0.0f,
         0.0f,  0.5f,  0.0f,  0.707f, -0.707f, 0.0f,
        
        // Cara izquierda (X = -0.5) - Normal apunta hacia X negativo
        -0.5f, -0.5f, -0.5f, -0.707f, -0.707f, 0.0f,
        -0.5f, -0.5f,  0.5f, -0.707f, -0.707f, 0.0f,
         0.0f,  0.5f,  0.0f, -0.707f, -0.707f, 0.0f,
        
        // Base (Y = -0.5) - Normal apunta hacia Y negativo (2 triángulos)
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f
    };
    
    // Índices (cada cara es un triángulo, la base son 2 triángulos)
    unsigned int pyramidIndices[] = {
        // Caras laterales (triángulos)
        0, 1, 2,   // Frontal
        3, 4, 5,   // Trasera
        6, 7, 8,   // Derecha
        9, 10, 11, // Izquierda
        // Base (2 triángulos)
        12, 13, 14,
        12, 14, 15
    };
    
    // Copiar datos a los vectores
    int numVertices = sizeof(pyramidVertices) / sizeof(pyramidVertices[0]);
    for (int i = 0; i < numVertices; i++) {
        vertices.push_back(pyramidVertices[i]);
    }
    
    int numIndices = sizeof(pyramidIndices) / sizeof(pyramidIndices[0]);
    for (int i = 0; i < numIndices; i++) {
        indices.push_back(pyramidIndices[i]);
    }
    
    setupBuffers();
}

Pyramid::~Pyramid() {
    cleanup();
}

void Pyramid::cleanup() {
    if (VAO) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        VAO = VBO = EBO = 0;
    }
}

void Pyramid::draw() {
    if (VAO) {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
}

void Pyramid::setupBuffers() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    
    // Posiciones
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Normales
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glBindVertexArray(0);
}
// src/main.cpp
#include <GLFW/glfw3.h>
#include <iostream>
#include "Tortuga.h"

int main() {
    if (!glfwInit()) {
        std::cerr << "Error GLFW\n";
        return -1;
    }
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Tortuga Logo - Proyecto Organizado", nullptr, nullptr);
    
    if (!window) {
        std::cerr << "Error ventana\n";
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    
    // Crear la tortuga
    Tortuga tortuga(0.0f, 0.0f, 0.01f);
    
    bool rPressed = false;
    bool wPressed = false;
    bool cPressed = false;
    
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Control de rastro (W)
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            if (!wPressed) {
                tortuga.toggleRastro();
                wPressed = true;
            }
        } else {
            wPressed = false;
        }
        
        // Limpiar rastro (C)
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
            if (!cPressed) {
                tortuga.limpiarRastro();
                cPressed = true;
            }
        } else {
            cPressed = false;
        }
        
        // Movimiento (flecha arriba)
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            tortuga.avanzar();
        }
        
        // Rotación (R)
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
            if (!rPressed) {
                if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
                    glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS)
                    tortuga.rotar(-90.0f);
                else
                    tortuga.rotar(90.0f);
                
                rPressed = true;
            }
        } else {
            rPressed = false;
        }
        
        // Dibujo
        tortuga.dibujarRastro();
        tortuga.dibujar();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
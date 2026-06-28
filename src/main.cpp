#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "Sphere.h"
#include "TextureLoader.h"

// Shaders
const char* vertexShaderSource = R"glsl(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;
    
    out vec3 TexCoords;
    
    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    
    void main() {
        TexCoords = aPos;
        gl_Position = projection * view * model * vec4(aPos, 1.0);
    }
)glsl";

const char* fragmentShaderSource = R"glsl(
    #version 330 core
    out vec4 FragColor;
    in vec3 TexCoords;
    
    uniform samplerCube skybox;
    
    void main() {
        FragColor = texture(skybox, TexCoords);
    }
)glsl";

int main() {
    std::cout << "Esfera PP - Perritos" << std::endl;

    // Inicializar GLFW
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Cubemap Sphere", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    
    // Inicializar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    glEnable(GL_DEPTH_TEST);
    
    // Cargar shaders
    unsigned int shaderProgram = TextureLoader::loadShader(vertexShaderSource, fragmentShaderSource);
    if (!shaderProgram) {
        std::cout << "Failed to load shaders" << std::endl;
        return -1;
    }
    
    // Crear esfera
    Sphere sphere(1.0f, 64, 64);
    
    // Cargar textura
    std::cout << "\n=== Loading cubemap texture ===" << std::endl;
    std::string imagePath = "../images/skybox.png";
    unsigned int cubemapTexture = TextureLoader::loadEquirectangularCubemap(imagePath);
    
    if (cubemapTexture == 0) {
        std::cout << "\nUsing procedural texture as fallback..." << std::endl;
        cubemapTexture = TextureLoader::createProceduralCubemap();
        std::cout << "✓ Procedural texture created successfully" << std::endl;
    } else {
        std::cout << "✓ Cubemap texture created successfully" << std::endl;
    }
    
    // Variables de rotación
    float rotationX = 0.0f;
    float rotationY = 0.0f;
    float rotationSpeed = 0.02f;
    
    std::cout << "\n=== Controls ===" << std::endl;
    std::cout << "→ Arrow keys to rotate sphere" << std::endl;
    std::cout << "→ ESC to exit" << std::endl;
    std::cout << "================\n" << std::endl;
    
    // Loop principal
    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
            
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
            rotationY += rotationSpeed;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
            rotationY -= rotationSpeed;
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
            rotationX += rotationSpeed;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
            rotationX -= rotationSpeed;
        
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        glUseProgram(shaderProgram);
        
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        
        glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
        
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        glUniform1i(glGetUniformLocation(shaderProgram, "skybox"), 0);
        
        sphere.draw();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    sphere.cleanup();
    glDeleteProgram(shaderProgram);
    glDeleteTextures(1, &cubemapTexture);
    
    glfwTerminate();
    return 0;
}

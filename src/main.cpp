#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "Sphere.h"
#include "Cube.h"
#include "Pyramid.h"
#include "TextureLoader.h"

// Shaders
const char* vertexShaderSource = R"glsl(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;
    
    out vec3 TexCoords;
    out vec3 Normal;
    out vec3 FragPos;
    
    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    
    void main() {
        TexCoords = aPos;
        Normal = mat3(transpose(inverse(model))) * aNormal;
        FragPos = vec3(model * vec4(aPos, 1.0));
        gl_Position = projection * view * model * vec4(aPos, 1.0);
    }
)glsl";

const char* fragmentShaderSource = R"glsl(
    #version 330 core
    out vec4 FragColor;
    in vec3 TexCoords;
    in vec3 Normal;
    in vec3 FragPos;
    
    uniform samplerCube skybox;
    
    // Múltiples luces
    uniform vec3 lightPos1;
    uniform vec3 lightPos2;
    uniform vec3 lightPos3;
    uniform vec3 lightPos4;
    uniform vec3 viewPos;
    
    void main() {
        // Color base de la textura
        vec3 texColor = texture(skybox, TexCoords).rgb;
        vec3 norm = normalize(Normal);
        
        // Configuración de luces
        vec3 lightColors[4];
        lightColors[0] = vec3(1.0, 0.8, 0.6);  // Luz cálida
        lightColors[1] = vec3(0.6, 0.8, 1.0);  // Luz fría
        lightColors[2] = vec3(0.8, 1.0, 0.8);  // Luz verde
        lightColors[3] = vec3(1.0, 0.6, 0.8);  // Luz rosa
        
        vec3 lightPositions[4];
        lightPositions[0] = lightPos1;
        lightPositions[1] = lightPos2;
        lightPositions[2] = lightPos3;
        lightPositions[3] = lightPos4;
        
        // Acumular iluminación de todas las luces
        vec3 totalDiffuse = vec3(0.0);
        vec3 totalSpecular = vec3(0.0);
        vec3 ambient = vec3(0.3, 0.3, 0.3);  // Luz ambiental base
        
        for (int i = 0; i < 4; i++) {
            vec3 lightDir = normalize(lightPositions[i] - FragPos);
            
            // Difuso
            float diff = max(dot(norm, lightDir), 0.0);
            totalDiffuse += diff * lightColors[i] * 0.6;
            
            // Especular
            vec3 viewDir = normalize(viewPos - FragPos);
            vec3 reflectDir = reflect(-lightDir, norm);
            float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16.0);
            totalSpecular += spec * lightColors[i] * 0.3;
        }
        
        // Color final
        vec3 finalColor = (ambient + totalDiffuse + totalSpecular) * texColor;
        FragColor = vec4(finalColor, 1.0);
    }
)glsl";

int main() {
    // Inicializar GLFW
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(1024, 768, "Sphere, Cube & Pyramid - Multiple Lights", NULL, NULL);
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
    glDepthFunc(GL_LESS);
    
    // Cargar shaders
    unsigned int shaderProgram = TextureLoader::loadShader(vertexShaderSource, fragmentShaderSource);
    if (!shaderProgram) {
        std::cout << "Failed to load shaders" << std::endl;
        return -1;
    }
    
    // Crear figuras
    Sphere sphere(0.6f, 32, 32);
    Cube cube;
    Pyramid pyramid;
    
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
    
    // Posición de las luces (alrededor de las figuras)
    glm::vec3 lightPos1 = glm::vec3(3.0f, 3.0f, 3.0f);   // Derecha-arriba-frente
    glm::vec3 lightPos2 = glm::vec3(-3.0f, 2.0f, 3.0f);  // Izquierda-arriba-frente
    glm::vec3 lightPos3 = glm::vec3(0.0f, 4.0f, -3.0f);  // Arriba-detrás
    glm::vec3 lightPos4 = glm::vec3(0.0f, 1.0f, 4.0f);   // Frente-medio
    
    std::cout << "\n=== Controls ===" << std::endl;
    std::cout << "→ Arrow keys to rotate all objects" << std::endl;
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
        
        // Configurar matriz de proyección y vista
        glm::vec3 cameraPos = glm::vec3(0.0f, 1.5f, 4.0f);
        glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1024.0f / 768.0f, 0.1f, 100.0f);
        
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        
        // Uniformes de las 4 luces
        glUniform3fv(glGetUniformLocation(shaderProgram, "lightPos1"), 1, &lightPos1[0]);
        glUniform3fv(glGetUniformLocation(shaderProgram, "lightPos2"), 1, &lightPos2[0]);
        glUniform3fv(glGetUniformLocation(shaderProgram, "lightPos3"), 1, &lightPos3[0]);
        glUniform3fv(glGetUniformLocation(shaderProgram, "lightPos4"), 1, &lightPos4[0]);
        glUniform3fv(glGetUniformLocation(shaderProgram, "viewPos"), 1, &cameraPos[0]);
        
        // Textura
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        glUniform1i(glGetUniformLocation(shaderProgram, "skybox"), 0);
        
        // Matriz de rotación base
        glm::mat4 baseRotation = glm::rotate(glm::mat4(1.0f), rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        baseRotation = glm::rotate(baseRotation, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        
        // Dibujar ESFERA (izquierda)
        glm::mat4 sphereModel = glm::translate(baseRotation, glm::vec3(-1.2f, 0.0f, 0.0f));
        sphereModel = glm::scale(sphereModel, glm::vec3(0.7f, 0.7f, 0.7f));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(sphereModel));
        sphere.draw();
        
        // Dibujar CUBO (centro)
        glm::mat4 cubeModel = glm::translate(baseRotation, glm::vec3(0.0f, 0.0f, 0.0f));
        cubeModel = glm::scale(cubeModel, glm::vec3(0.7f, 0.7f, 0.7f));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(cubeModel));
        cube.draw();
        
        // Dibujar PIRÁMIDE (derecha)
        glm::mat4 pyramidModel = glm::translate(baseRotation, glm::vec3(1.2f, 0.0f, 0.0f));
        pyramidModel = glm::scale(pyramidModel, glm::vec3(0.7f, 0.7f, 0.7f));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(pyramidModel));
        pyramid.draw();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Limpiar recursos
    sphere.cleanup();
    cube.cleanup();
    pyramid.cleanup();
    glDeleteProgram(shaderProgram);
    glDeleteTextures(1, &cubemapTexture);
    
    glfwTerminate();
    return 0;
}

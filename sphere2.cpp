#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <SOIL/SOIL.h>  // Usar SOIL en lugar de stb_image

// Shaders (vertex y fragment)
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

// Clase para la esfera
class Sphere {
public:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    unsigned int VAO, VBO, EBO;
    
    Sphere(float radius, int sectorCount, int stackCount) {
        buildSphere(radius, sectorCount, stackCount);
        setupBuffers();
    }
    
    void draw() {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
    
private:
    void buildSphere(float radius, int sectorCount, int stackCount) {
        float x, y, z, xy;
        float nx, ny, nz, lengthInv = 1.0f / radius;
        
        float sectorStep = 2 * M_PI / sectorCount;
        float stackStep = M_PI / stackCount;
        float sectorAngle, stackAngle;
        
        for (int i = 0; i <= stackCount; ++i) {
            stackAngle = M_PI / 2 - i * stackStep;
            xy = radius * cosf(stackAngle);
            z = radius * sinf(stackAngle);
            
            for (int j = 0; j <= sectorCount; ++j) {
                sectorAngle = j * sectorStep;
                
                x = xy * cosf(sectorAngle);
                y = xy * sinf(sectorAngle);
                
                // Posición
                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);
                
                // Normal
                nx = x * lengthInv;
                ny = y * lengthInv;
                nz = z * lengthInv;
                vertices.push_back(nx);
                vertices.push_back(ny);
                vertices.push_back(nz);
            }
        }
        
        // Generar índices
        for (int i = 0; i < stackCount; ++i) {
            int k1 = i * (sectorCount + 1);
            int k2 = k1 + sectorCount + 1;
            
            for (int j = 0; j < sectorCount; ++j, ++k1, ++k2) {
                if (i != 0) {
                    indices.push_back(k1);
                    indices.push_back(k2);
                    indices.push_back(k1 + 1);
                }
                if (i != (stackCount - 1)) {
                    indices.push_back(k1 + 1);
                    indices.push_back(k2);
                    indices.push_back(k2 + 1);
                }
            }
        }
    }
    
    void setupBuffers() {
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
};

// Función para cargar una sola imagen y convertirla a cubemap usando SOIL
unsigned int loadEquirectangularCubemap(const std::string& imagePath) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    
    // Cargar imagen con SOIL
    int width, height;
    unsigned char* data = SOIL_load_image(imagePath.c_str(), &width, &height, 0, SOIL_LOAD_RGB);
    
    if (!data) {
        std::cout << "✗ Failed to load image: " << imagePath << std::endl;
        std::cout << "  SOIL error: " << SOIL_last_result() << std::endl;
        return 0;
    }
    
    std::cout << "✓ Loaded image: " << width << "x" << height << std::endl;
    
    // Tamaño de cada cara del cubemap
    int faceSize = 1024;
    
    // Direcciones de los vectores para cada cara del cubemap
    glm::vec3 faceDirections[6] = {
        glm::vec3(1.0f, 0.0f, 0.0f),   // +X (Right)
        glm::vec3(-1.0f, 0.0f, 0.0f),  // -X (Left)
        glm::vec3(0.0f, 1.0f, 0.0f),   // +Y (Top)
        glm::vec3(0.0f, -1.0f, 0.0f),  // -Y (Bottom)
        glm::vec3(0.0f, 0.0f, 1.0f),   // +Z (Front)
        glm::vec3(0.0f, 0.0f, -1.0f)   // -Z (Back)
    };
    
    glm::vec3 up[6] = {
        glm::vec3(0.0f, -1.0f, 0.0f),  // Right
        glm::vec3(0.0f, -1.0f, 0.0f),  // Left
        glm::vec3(0.0f, 0.0f, 1.0f),   // Top
        glm::vec3(0.0f, 0.0f, -1.0f),  // Bottom
        glm::vec3(0.0f, -1.0f, 0.0f),  // Front
        glm::vec3(0.0f, -1.0f, 0.0f)   // Back
    };
    
    glm::vec3 right[6] = {
        glm::vec3(0.0f, 0.0f, -1.0f),  // Right
        glm::vec3(0.0f, 0.0f, 1.0f),   // Left
        glm::vec3(1.0f, 0.0f, 0.0f),   // Top
        glm::vec3(1.0f, 0.0f, 0.0f),   // Bottom
        glm::vec3(1.0f, 0.0f, 0.0f),   // Front
        glm::vec3(-1.0f, 0.0f, 0.0f)   // Back
    };
    
    // Generar cada cara del cubemap
    for (int face = 0; face < 6; face++) {
        unsigned char* faceData = new unsigned char[faceSize * faceSize * 3];
        
        // Para cada píxel de la cara
        for (int y = 0; y < faceSize; y++) {
            for (int x = 0; x < faceSize; x++) {
                // Coordenadas UV normalizadas (-1 a 1)
                float u = (2.0f * (x + 0.5f) / faceSize) - 1.0f;
                float v = (2.0f * (y + 0.5f) / faceSize) - 1.0f;
                
                // Calcular dirección del rayo
                glm::vec3 dir = faceDirections[face] * 1.0f + 
                               right[face] * u + 
                               up[face] * v;
                dir = glm::normalize(dir);
                
                // Convertir dirección a coordenadas equirectangulares
                float theta = atan2(dir.x, dir.z);
                float phi = asin(dir.y);
                
                // Coordenadas UV de la imagen equirectangular
                float uImg = (theta + M_PI) / (2.0f * M_PI);
                float vImg = (phi + M_PI / 2.0f) / M_PI;
                
                // Muestrear la imagen
                int px = (int)(uImg * width) % width;
                int py = (int)(vImg * height) % height;
                
                int idx = (py * width + px) * 3;
                int dstIdx = (y * faceSize + x) * 3;
                
                faceData[dstIdx + 0] = data[idx + 0];
                faceData[dstIdx + 1] = data[idx + 1];
                faceData[dstIdx + 2] = data[idx + 2];
            }
        }
        
        // Subir la cara al cubemap
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGB, 
                     faceSize, faceSize, 0, GL_RGB, GL_UNSIGNED_BYTE, faceData);
        
        delete[] faceData;
        std::cout << "  Generated face " << face + 1 << "/6" << std::endl;
    }
    
    SOIL_free_image_data(data);
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    
    return textureID;
}

// Función para crear una textura procedural de respaldo
unsigned int createProceduralCubemap() {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    
    // Colores para cada cara
    unsigned char colors[6][3] = {
        {255, 50, 50},    // right - Rojo
        {50, 255, 50},    // left - Verde
        {50, 50, 255},    // top - Azul
        {255, 255, 50},   // bottom - Amarillo
        {255, 50, 255},   // front - Magenta
        {50, 255, 255}    // back - Cyan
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

int main() {
    // Inicializar GLFW
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Cubemap Sphere - One Image", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    
    // Inicializar GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }
    
    // Configurar OpenGL
    glEnable(GL_DEPTH_TEST);
    
    // Compilar shaders
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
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
    
    // Crear esfera
    Sphere sphere(1.0f, 64, 64);
    
    // Cargar textura
    std::cout << "\n=== Loading cubemap texture ===" << std::endl;
    
    // CAMBIA ESTE NOMBRE por el de tu imagen
    std::string imagePath = "skybox.png";
    unsigned int cubemapTexture = loadEquirectangularCubemap(imagePath);
    
    // Si falla, usa textura procedural
    if (cubemapTexture == 0) {
        std::cout << "\nUsing procedural texture as fallback..." << std::endl;
        cubemapTexture = createProceduralCubemap();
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
        // Procesar entrada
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
        
        // Renderizar
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        glUseProgram(shaderProgram);
        
        // Matrices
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
    
    // Limpiar recursos
    glDeleteVertexArrays(1, &sphere.VAO);
    glDeleteBuffers(1, &sphere.VBO);
    glDeleteBuffers(1, &sphere.EBO);
    glDeleteProgram(shaderProgram);
    glDeleteTextures(1, &cubemapTexture);
    
    glfwTerminate();
    return 0;
}
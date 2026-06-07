#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <vector>

float angle = 0.0f;

// PRIMERO definir la estructura Punto
struct Punto {
    float x, y;
};

// LUEGO usar Punto en Segmento
struct Segmento {
    std::vector<Punto> puntos;  // Cada segmento es una línea continua
};

std::vector<Segmento> rastro;  // Lista de segmentos independientes
bool dejandoRastro = false;

void rotatePoint(float cx, float cy, float angleDeg, float &x, float &y) {
    float rad = -angleDeg * 3.1415926f / 180.0f;

    float dx = x - cx;
    float dy = y - cy;

    float rx = dx * cos(rad) - dy * sin(rad);
    float ry = dx * sin(rad) + dy * cos(rad);

    x = cx + rx;
    y = cy + ry;
}

void drawCircle(float cx, float cy, float r, float angle) {
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.1f, 0.6f, 0.1f);

    glVertex2f(cx, cy);

    for (int i = 0; i <= 20; i++) {
        float a = angle + i * 2.0f * 3.1415926f / 20.0f;
        float x = cx + cos(a) * r;
        float y = cy + sin(a) * r;
        glVertex2f(x, y);
    }

    glEnd();
}

void drawTurtle(float x, float y) {
    float cx = x, cy = y;

    // ======================
    // CUERPO (óvalo simple)
    // ======================
    float x1 = x - 0.12f, y1 = y - 0.06f;
    float x2 = x + 0.12f, y2 = y - 0.06f;
    float x3 = x + 0.12f, y3 = y + 0.06f;
    float x4 = x - 0.12f, y4 = y + 0.06f;

    rotatePoint(cx, cy, angle, x1, y1);
    rotatePoint(cx, cy, angle, x2, y2);
    rotatePoint(cx, cy, angle, x3, y3);
    rotatePoint(cx, cy, angle, x4, y4);

    glColor3f(0.2f, 0.8f, 0.2f);

    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
        glVertex2f(x4, y4);
    glEnd();

    // ======================
    // CABEZA (círculo)
    // ======================
    float hx = x + 0.15f;
    float hy = y;

    rotatePoint(cx, cy, angle, hx, hy);

    drawCircle(hx, hy, 0.04f, angle);

    // ======================
    // PATAS (4 líneas)
    // ======================
    glColor3f(0.1f, 0.5f, 0.1f);

    float legs[4][4] = {
        {-0.08f, -0.07f, -0.12f, -0.12f}, // izq abajo
        {-0.08f,  0.07f, -0.12f,  0.12f}, // izq arriba
        { 0.08f, -0.07f,  0.12f, -0.12f}, // der abajo
        { 0.08f,  0.07f,  0.12f,  0.12f}  // der arriba
    };

    glBegin(GL_LINES);
    for (int i = 0; i < 4; i++) {
        float lx1 = x + legs[i][0];
        float ly1 = y + legs[i][1];
        float lx2 = x + legs[i][2];
        float ly2 = y + legs[i][3];

        rotatePoint(cx, cy, angle, lx1, ly1);
        rotatePoint(cx, cy, angle, lx2, ly2);

        glVertex2f(lx1, ly1);
        glVertex2f(lx2, ly2);
    }
    glEnd();
}

void dibujarRastro() {
    glColor3f(1.0f, 0.8f, 0.2f);  // Color amarillo/naranja
    glLineWidth(2.0f);
    
    // Dibujar cada segmento independientemente
    for (const auto& segmento : rastro) {
        if (segmento.puntos.size() < 2) continue;
        
        glBegin(GL_LINE_STRIP);
        for (const auto& punto : segmento.puntos) {
            glVertex2f(punto.x, punto.y);
        }
        glEnd();
    }
    
    glLineWidth(1.0f);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Error GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Tortuga Logo - Rastro por Segmentos", nullptr, nullptr);

    if (!window) {
        std::cerr << "Error ventana\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    float x = 0.0f;
    float y = 0.0f;
    float speed = 0.01f;

    bool rPressed = false;
    bool wPressed = false;

    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // ======================
        // CONTROL DE RASTRO (tecla W)
        // ======================
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            if (!wPressed) {
                dejandoRastro = !dejandoRastro;
                wPressed = true;
                
                if (dejandoRastro) {
                    // Comenzar un NUEVO segmento (sin conexión al anterior)
                    rastro.push_back(Segmento());
                    // Añadir la posición actual como primer punto del nuevo segmento
                    rastro.back().puntos.push_back({x, y});
                    std::cout << "Rastro ACTIVADO - Nuevo segmento" << std::endl;
                } else {
                    std::cout << "Rastro DESACTIVADO" << std::endl;
                }
            }
        } else {
            wPressed = false;
        }

        // ======================
        // MOVIMIENTO HACIA ADELANTE (flecha arriba)
        // ======================
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            // Calcular dirección
            float radAngle = -angle * 3.1415926f / 180.0f;
            float dirX = cos(radAngle);
            float dirY = sin(radAngle);
            
            // Mover
            x += dirX * speed;
            y += dirY * speed;
            
            // Si está activado el rastro y hay al menos un segmento, añadir punto
            if (dejandoRastro && !rastro.empty()) {
                rastro.back().puntos.push_back({x, y});
            }
        }

        // ======================
        // ROTACIÓN (tecla R)
        // ======================
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
            if (!rPressed) {
                if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
                    glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS)
                    angle -= 90.0f;
                else
                    angle += 90.0f;

                rPressed = true;
            }
        } else {
            rPressed = false;
        }

        // ======================
        // DIBUJO
        // ======================
        dibujarRastro();
        drawTurtle(x, y);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <vector>

// ======================
// ESTRUCTURAS AUXILIARES
// ======================
struct Punto {
    float x, y;
};

struct Segmento {
    std::vector<Punto> puntos;
};

// ======================
// CLASE TORTUGA
// ======================
class Tortuga {
private:
    float x, y;           // Posición
    float angle;          // Orientación en grados
    float speed;          // Velocidad de movimiento
    std::vector<Segmento> rastro;
    bool dejandoRastro;
    
    // Métodos privados
    void rotatePoint(float cx, float cy, float angleDeg, float &px, float &py) {
        float rad = -angleDeg * 3.1415926f / 180.0f;
        float dx = px - cx;
        float dy = py - cy;
        float rx = dx * cos(rad) - dy * sin(rad);
        float ry = dx * sin(rad) + dy * cos(rad);
        px = cx + rx;
        py = cy + ry;
    }
    
    void drawCircle(float cx, float cy, float r) {
        glBegin(GL_TRIANGLE_FAN);
        glColor3f(0.1f, 0.6f, 0.1f);
        glVertex2f(cx, cy);
        
        for (int i = 0; i <= 20; i++) {
            float a = i * 2.0f * 3.1415926f / 20.0f;
            float xp = cx + cos(a) * r;
            float yp = cy + sin(a) * r;
            glVertex2f(xp, yp);
        }
        glEnd();
    }
    
public:
    // Constructor
    Tortuga(float startX = 0.0f, float startY = 0.0f, float startSpeed = 0.01f) 
        : x(startX), y(startY), angle(0.0f), speed(startSpeed), dejandoRastro(false) {
        std::cout << "Tortuga creada en (" << x << ", " << y << ")" << std::endl;
    }
    
    // Destructor
    ~Tortuga() {
        std::cout << "Tortuga destruida" << std::endl;
    }
    
    // ======================
    // MÉTODOS PÚBLICOS
    // ======================
    
    // Movimiento hacia adelante
    void avanzar() {
        float radAngle = -angle * 3.1415926f / 180.0f;
        float dirX = cos(radAngle);
        float dirY = sin(radAngle);
        
        x += dirX * speed;
        y += dirY * speed;
        
        // Registrar rastro si está activo
        if (dejandoRastro && !rastro.empty()) {
            rastro.back().puntos.push_back({x, y});
        }
    }
    
    // Rotación
    void rotar(float grados) {
        angle += grados;
        // Normalizar ángulo
        if (angle >= 360.0f) angle -= 360.0f;
        if (angle < 0.0f) angle += 360.0f;
    }
    
    // Activar/Desactivar rastro
    void toggleRastro() {
        dejandoRastro = !dejandoRastro;
        
        if (dejandoRastro) {
            // Comenzar nuevo segmento
            rastro.push_back(Segmento());
            rastro.back().puntos.push_back({x, y});
            std::cout << "Rastro ACTIVADO - Nuevo segmento en (" << x << ", " << y << ")" << std::endl;
        } else {
            std::cout << "Rastro DESACTIVADO" << std::endl;
        }
    }
    
    // Limpiar todo el rastro
    void limpiarRastro() {
        rastro.clear();
        std::cout << "Rastro limpiado" << std::endl;
    }
    
    // Obtener posición
    void getPosicion(float &posX, float &posY) const {
        posX = x;
        posY = y;
    }
    
    // Obtener ángulo
    float getAngulo() const {
        return angle;
    }
    
    // Dibujar la tortuga
    void dibujar() const {
        float cx = x, cy = y;
        
        // ======================
        // CUERPO (óvalo simple)
        // ======================
        float x1 = x - 0.12f, y1 = y - 0.06f;
        float x2 = x + 0.12f, y2 = y - 0.06f;
        float x3 = x + 0.12f, y3 = y + 0.06f;
        float x4 = x - 0.12f, y4 = y + 0.06f;
        
        // Necesitamos una copia no constante para rotar
        float px1 = x1, py1 = y1;
        float px2 = x2, py2 = y2;
        float px3 = x3, py3 = y3;
        float px4 = x4, py4 = y4;
        
        const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, px1, py1);
        const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, px2, py2);
        const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, px3, py3);
        const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, px4, py4);
        
        glColor3f(0.2f, 0.8f, 0.2f);
        glBegin(GL_QUADS);
            glVertex2f(px1, py1);
            glVertex2f(px2, py2);
            glVertex2f(px3, py3);
            glVertex2f(px4, py4);
        glEnd();
        
        // ======================
        // CABEZA (círculo)
        // ======================
        float hx = x + 0.15f;
        float hy = y;
        float phx = hx, phy = hy;
        const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, phx, phy);
        const_cast<Tortuga*>(this)->drawCircle(phx, phy, 0.04f);
        
        // ======================
        // PATAS (4 líneas)
        // ======================
        glColor3f(0.1f, 0.5f, 0.1f);
        
        float legs[4][4] = {
            {-0.08f, -0.07f, -0.12f, -0.12f},
            {-0.08f,  0.07f, -0.12f,  0.12f},
            { 0.08f, -0.07f,  0.12f, -0.12f},
            { 0.08f,  0.07f,  0.12f,  0.12f}
        };
        
        glBegin(GL_LINES);
        for (int i = 0; i < 4; i++) {
            float lx1 = x + legs[i][0];
            float ly1 = y + legs[i][1];
            float lx2 = x + legs[i][2];
            float ly2 = y + legs[i][3];
            
            float plx1 = lx1, ply1 = ly1;
            float plx2 = lx2, ply2 = ly2;
            
            const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, plx1, ply1);
            const_cast<Tortuga*>(this)->rotatePoint(cx, cy, angle, plx2, ply2);
            
            glVertex2f(plx1, ply1);
            glVertex2f(plx2, ply2);
        }
        glEnd();
    }
    
    // Dibujar el rastro
    void dibujarRastro() const {
        glColor3f(1.0f, 0.8f, 0.2f);
        glLineWidth(2.0f);
        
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
};

// ======================
// MAIN
// ======================
int main() {
    if (!glfwInit()) {
        std::cerr << "Error GLFW\n";
        return -1;
    }
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Tortuga Logo - Clase Tortuga", nullptr, nullptr);
    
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
        
        // ======================
        // CONTROL DE RASTRO (tecla W)
        // ======================
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            if (!wPressed) {
                tortuga.toggleRastro();
                wPressed = true;
            }
        } else {
            wPressed = false;
        }
        
        // ======================
        // LIMPIAR RASTRO (tecla C)
        // ======================
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
            if (!cPressed) {
                tortuga.limpiarRastro();
                cPressed = true;
            }
        } else {
            cPressed = false;
        }
        
        // ======================
        // MOVIMIENTO (flecha arriba)
        // ======================
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            tortuga.avanzar();
        }
        
        // ======================
        // ROTACIÓN (tecla R)
        // ======================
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
        
        // ======================
        // DIBUJO
        // ======================
        tortuga.dibujarRastro();
        tortuga.dibujar();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
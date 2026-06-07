#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

float angle = 0.0f;

void rotatePoint(float cx, float cy, float angleDeg, float &x, float &y) {
    float rad = - angleDeg * 3.1415926f / 180.0f;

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

int main() {
    if (!glfwInit()) {
        std::cerr << "Error GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Tortuga Logo OpenGL", nullptr, nullptr);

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

    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // ======================
        // MOVIMIENTO
        // ======================
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
            x -= speed;

        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
            x += speed;

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
            y += speed;

        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
            y -= speed;

        // ======================
        // ROTACIÓN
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
        drawTurtle(x, y);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
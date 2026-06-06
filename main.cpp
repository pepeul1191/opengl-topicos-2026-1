#include <GLFW/glfw3.h>
#include <iostream>

int main() {
    if (!glfwInit()) {
        std::cerr << "Error GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Primitivas OpenGL", nullptr, nullptr);

    if (!window) {
        std::cerr << "Error ventana\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    float x = 0.6f;
    float y = -0.4f;
    float speed = 0.01f;

    while (!glfwWindowShouldClose(window)) {

        // Color de fondo
        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // =========================
        // INPUT TECLADO
        // =========================
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            x -= speed;

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            x += speed;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            y += speed;

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            y -= speed;

        // =========================
        // PRIMITIVAS (OpenGL viejo)
        // =========================

        // TRIÁNGULO
        glBegin(GL_TRIANGLES);
            glColor3f(1.0f, 0.0f, 0.0f); // rojo
            glVertex2f(-0.6f, -0.3f);

            glColor3f(0.0f, 1.0f, 0.0f); // verde
            glVertex2f(0.0f, 0.6f);

            glColor3f(0.0f, 0.0f, 1.0f); // azul
            glVertex2f(x, y);
        glEnd();

        // LÍNEA
        glBegin(GL_LINES);
            glColor3f(1.0f, 1.0f, 0.0f); // amarillo
            glVertex2f(-1.0f, 0.0f);
            glVertex2f(1.0f, 0.0f);
        glEnd();

        // PUNTOS
        glPointSize(10.0f);
        glBegin(GL_POINTS);
            glColor3f(1.0f, 0.0f, 1.0f); // magenta
            glVertex2f(0.0f, 0.0f);
            glVertex2f(-0.8f, 0.8f);
            glVertex2f(0.8f, 0.8f);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
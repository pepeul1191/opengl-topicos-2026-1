// src/Tortuga.cpp
#include "Tortuga.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

// Constructor
Tortuga::Tortuga(float startX, float startY, float startSpeed)
    : x(startX), y(startY), angle(0.0f), speed(startSpeed), dejandoRastro(false) {
    std::cout << "Tortuga creada en (" << x << ", " << y << ")" << std::endl;
}

// Destructor
Tortuga::~Tortuga() {
    std::cout << "Tortuga destruida" << std::endl;
}

// Rotación de puntos
void Tortuga::rotatePoint(float cx, float cy, float angleDeg, float &px, float &py) {
    float rad = -angleDeg * 3.1415926f / 180.0f;
    float dx = px - cx;
    float dy = py - cy;
    float rx = dx * cos(rad) - dy * sin(rad);
    float ry = dx * sin(rad) + dy * cos(rad);
    px = cx + rx;
    py = cy + ry;
}

// Dibujar círculo
void Tortuga::drawCircle(float cx, float cy, float r) const {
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

// Avanzar
void Tortuga::avanzar() {
    float radAngle = -angle * 3.1415926f / 180.0f;
    float dirX = cos(radAngle);
    float dirY = sin(radAngle);
    
    x += dirX * speed;
    y += dirY * speed;
    
    // Registrar rastro si está activo
    if (dejandoRastro && !rastro.empty()) {
        rastro.back().agregarPunto(x, y);
    }
}

// Rotar
void Tortuga::rotar(float grados) {
    angle += grados;
    // Normalizar ángulo
    if (angle >= 360.0f) angle -= 360.0f;
    if (angle < 0.0f) angle += 360.0f;
}

// Activar/Desactivar rastro
void Tortuga::toggleRastro() {
    dejandoRastro = !dejandoRastro;
    
    if (dejandoRastro) {
        // Comenzar nuevo segmento
        rastro.push_back(Segmento());
        rastro.back().agregarPunto(x, y);
        std::cout << "Rastro ACTIVADO - Nuevo segmento en (" << x << ", " << y << ")" << std::endl;
    } else {
        std::cout << "Rastro DESACTIVADO" << std::endl;
    }
}

// Limpiar rastro
void Tortuga::limpiarRastro() {
    rastro.clear();
    std::cout << "Rastro limpiado" << std::endl;
}

// Getters
void Tortuga::getPosicion(float &posX, float &posY) const {
    posX = x;
    posY = y;
}

float Tortuga::getAngulo() const {
    return angle;
}

// Dibujar tortuga
void Tortuga::dibujar() const {
    float cx = x, cy = y;
    
    // CUERPO
    float px1 = x - 0.12f, py1 = y - 0.06f;
    float px2 = x + 0.12f, py2 = y - 0.06f;
    float px3 = x + 0.12f, py3 = y + 0.06f;
    float px4 = x - 0.12f, py4 = y + 0.06f;
    
    // Necesitamos una copia no constante para rotar
    Tortuga* nonConstThis = const_cast<Tortuga*>(this);
    nonConstThis->rotatePoint(cx, cy, angle, px1, py1);
    nonConstThis->rotatePoint(cx, cy, angle, px2, py2);
    nonConstThis->rotatePoint(cx, cy, angle, px3, py3);
    nonConstThis->rotatePoint(cx, cy, angle, px4, py4);
    
    glColor3f(0.2f, 0.8f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(px1, py1);
        glVertex2f(px2, py2);
        glVertex2f(px3, py3);
        glVertex2f(px4, py4);
    glEnd();
    
    // CABEZA
    float hx = x + 0.15f, hy = y;
    float phx = hx, phy = hy;
    nonConstThis->rotatePoint(cx, cy, angle, phx, phy);
    nonConstThis->drawCircle(phx, phy, 0.04f);
    
    // PATAS
    glColor3f(0.1f, 0.5f, 0.1f);
    float legs[4][4] = {
        {-0.08f, -0.07f, -0.12f, -0.12f},
        {-0.08f,  0.07f, -0.12f,  0.12f},
        { 0.08f, -0.07f,  0.12f, -0.12f},
        { 0.08f,  0.07f,  0.12f,  0.12f}
    };
    
    glBegin(GL_LINES);
    for (int i = 0; i < 4; i++) {
        float lx1 = x + legs[i][0], ly1 = y + legs[i][1];
        float lx2 = x + legs[i][2], ly2 = y + legs[i][3];
        
        float plx1 = lx1, ply1 = ly1;
        float plx2 = lx2, ply2 = ly2;
        
        nonConstThis->rotatePoint(cx, cy, angle, plx1, ply1);
        nonConstThis->rotatePoint(cx, cy, angle, plx2, ply2);
        
        glVertex2f(plx1, ply1);
        glVertex2f(plx2, ply2);
    }
    glEnd();
}

// Dibujar rastro
void Tortuga::dibujarRastro() const {
    glColor3f(1.0f, 0.8f, 0.2f);
    glLineWidth(2.0f);
    
    for (const auto& segmento : rastro) {
        if (!segmento.tienePuntos()) continue;
        
        glBegin(GL_LINE_STRIP);
        for (const auto& punto : segmento.getPuntos()) {
            glVertex2f(punto.x, punto.y);
        }
        glEnd();
    }
    
    glLineWidth(1.0f);
}
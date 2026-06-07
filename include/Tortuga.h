// include/Tortuga.h
#ifndef TORTUGA_H
#define TORTUGA_H

#include "Rastro.h"
#include <vector>

class Tortuga {
private:
    float x, y;           // Posición
    float angle;          // Orientación en grados
    float speed;          // Velocidad de movimiento
    std::vector<Segmento> rastro;
    bool dejandoRastro;
    
    // Métodos privados
    void rotatePoint(float cx, float cy, float angleDeg, float &px, float &py);
    void drawCircle(float cx, float cy, float r) const;
    
public:
    // Constructor y destructor
    Tortuga(float startX = 0.0f, float startY = 0.0f, float startSpeed = 0.01f);
    ~Tortuga();
    
    // Métodos principales
    void avanzar();
    void rotar(float grados);
    void toggleRastro();
    void limpiarRastro();
    
    // Getters
    void getPosicion(float &posX, float &posY) const;
    float getAngulo() const;
    
    // Dibujo
    void dibujar() const;
    void dibujarRastro() const;
};

#endif // TORTUGA_H
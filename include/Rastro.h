// include/Rastro.h
#ifndef RASTRO_H
#define RASTRO_H

#include "Punto.h"
#include <vector>

struct Segmento {
    std::vector<Punto> puntos;
    
    void agregarPunto(float x, float y) {
        puntos.push_back(Punto(x, y));
    }
    
    void limpiar() {
        puntos.clear();
    }
    
    bool tienePuntos() const {
        return puntos.size() >= 2;
    }
    
    const std::vector<Punto>& getPuntos() const {
        return puntos;
    }
};

#endif // RASTRO_H
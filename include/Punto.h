// include/Punto.h
 #ifndef PUNTO_H
#define PUNTO_H

struct Punto {
    float x, y;
    
    // Constructor
    Punto(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}
};

#endif // PUNTO_H
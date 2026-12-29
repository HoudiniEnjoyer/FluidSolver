#pragma once

#include "core/Grid.h"

struct Vector2f;

struct Vector2i { 
    int x; 
    int y;

    float length();

    explicit operator Vector2f() const;
    
    //TODO Overload en float OU Template Vector2 <int>
};

struct Vector2f { 
    float x; 
    float y; 

    float length();
    
    explicit operator Vector2i() const;

};

struct Vector3i { 
    int x; 
    int y;
    int z;

    //TODO Overload en float OU Template Vector2 <int>
};

struct Vector3f { 
    float x; 
    float y;
    float z;

};

struct VectorField2 {
    // Vector Field of 2 Grids u & v
    Grid u;
    Grid v;

};

Vector2i operator-(Vector2i v1, Vector2i v2);

Vector2f operator-(Vector2f v1, Vector2f v2);

Vector2f operator*(Vector2f v, float n);

Vector2f operator/(Vector2f v, float n);

// bool operator==(const Cell& object1, const Cell& object2) {
//     return (object1.x == object2.x) && (object1.y == object2.y); 
// }

// bool operator!=(const Cell& object1, const Cell& object2) {
//     return !(object1 == object2);
// }
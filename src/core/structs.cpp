#include "core/structs.h"
#include <algorithm>

float Vector2f::length() {
    return abs(x) + abs(y);
}

float Vector2i::length() {
    return abs(x) + abs(y);
}

Vector2f::operator Vector2i() const {
    return { static_cast <int> (x) , static_cast <int> (y) };
}

Vector2i::operator Vector2f() const {
    return { static_cast <float> (x) , static_cast <float> (y) };
}

Vector2i operator-(Vector2i v1, Vector2i v2) {
    Vector2i vresult = { v1.x - v2.x , v1.y - v2.y };
    return vresult;
}

Vector2f operator-(Vector2f v1, Vector2f v2) {
    Vector2f vresult = { v1.x - v2.x , v1.y - v2.y };
    return vresult;
}

Vector2f operator*(Vector2f v, float n) {
    Vector2f vresult = { v.x * n , v.y * n };
    return vresult;
}

Vector2f operator/(Vector2f v, float n) {
    Vector2f vresult = { v.x / n , v.y / n };
    return vresult;
}
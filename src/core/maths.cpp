#include "core/maths.h"

float Lerp(float a, float b, float weight) {
    return a + (b - a) * weight;
}
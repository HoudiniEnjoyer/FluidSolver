#pragma once

#include <array>
#include "core/Grid.h"
#include "core/structs.h"

float Lerp(float a, float b, float weight);

float BiLerp(const Grid& grid, Vector2f pos);

Vector2f SpeedAt(const Vector2f& pos, const VectorField2& vel);
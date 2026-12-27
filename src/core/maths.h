#pragma once

#include "core/Grid.h"
#include "core/structs.h"

float Lerp(float a, float b, float weight);

float BiLerp(const Grid& grid, Vector2f pos);
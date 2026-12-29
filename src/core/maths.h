#pragma once

#include <array>
#include "core/Grid.h"
#include "core/structs.h"

float Lerp(float a, float b, float weight);

float BiLerp(const Grid& grid, Vector2f pos);

std::array <Vector2i, 4> FacesOf(Vector2i cell);
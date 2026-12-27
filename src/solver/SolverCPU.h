#pragma once
#include "core/Grid.h"
#include "core/structs.h"

float Laplacian(const Cell& cell, const Grid& grid);

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity);

Grid Advect(const Grid& grid, float timestep, const Vector2f& vel);
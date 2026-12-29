#pragma once
#include "core/Grid.h"
#include "core/structs.h"

float Laplacian(const Vector2i& cell, const Grid& grid);

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity);

Grid Advect(const Grid& grid, float timestep, const VectorField2& vel);

Grid MeasureDivergence(const VectorField2& vel, const Grid& grid);
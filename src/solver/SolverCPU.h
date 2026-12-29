#pragma once
#include "core/Grid.h"
#include "core/structs.h"

float Laplacian(const Vector2i& cell, const Grid& grid);

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity);

Grid Advect(const Grid& grid, float timestep, const VectorField2& vel);

Grid MeasureDivergence(const VectorField2& vel, const Grid& grid);

Grid GaussSeidelPressure(const Grid& divergence, int iterations);

Grid JacobiPressure(const Grid& divergence, int iterations);

void UpdateVel(const Grid& pressure, VectorField2& vel);

void ProjectVel(VectorField2& vel, const Grid& grid, int iterations, bool gaussSeidel);

VectorField2 TransportVel(const VectorField2& vel, float timestep);
#pragma once
#include "core/Grid.h"
#include "core/structs.h"

float Laplacian(const Vector2i& cell, const Grid& grid, const Grid& collider);

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity, const Grid& collider);

Grid Advect(const Grid& grid, float timestep, const VectorField2& vel, const Grid& collider);

Grid MeasureDivergence(const VectorField2& vel, const Grid& grid);

Grid GaussSeidelPressure(const Grid& divergence, int iterations, const Grid& collider);

Grid JacobiPressure(const Grid& divergence, int iterations, const Grid& collider);

void UpdateVel(const Grid& pressure, VectorField2& vel, const Grid& collider);

void ProjectVel(VectorField2& vel, const Grid& grid, int iterations, bool gaussSeidel, const Grid& collider);

VectorField2 TransportVel(const VectorField2& vel, float timestep);

std::vector<Vector2i> CircleMask(const Vector2i& cell, int radius);

void CollSpeed(Grid collider, VectorField2& vel);
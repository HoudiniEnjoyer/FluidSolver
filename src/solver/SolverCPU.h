#pragma once
#include "core/Grid.h"
#include "core/structs.h"

float Laplacian(const Cell& cell, const Grid& grid);

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity);

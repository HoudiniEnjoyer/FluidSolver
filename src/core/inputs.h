#pragma once

#include "core/Grid.h"
#include "render/Window.h"
#include "core/structs.h"

void GridGradient(Grid& grid);

void GridRandom(Grid& grid);

void GridBrush(Grid& grid, Window& window);

VectorField2 VortexVelField(const Grid& grid, float speed_factor);

void MouseForce(VectorField2& vel, const Window& window, const Grid& grid, float timestep, float force, int radius);

Grid MaskToCollider(std::vector<Vector2i> mask, const Grid& grid);
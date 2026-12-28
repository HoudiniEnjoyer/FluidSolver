#include <cmath>
#include <algorithm>
#include "solver/SolverCPU.h"
#include "core/structs.h"
#include "core/maths.h"

float Laplacian(const Vector2i& cell, const Grid& grid) {
    // Returns the Laplacian of the value of the current Cell of a Grid
    float result = 0.0f;
    int r = 1;
    float cellSize = 1.0f;                      //TODO Remplacer par un attribute de Grid
    float center = grid.getCell(cell.x, cell.y);
    Vector2i gridRes = {grid.getWidth(), grid.getHeight()};

    // Consecutively add neighbours to result
    for(int i = -r; i <= r; i++) {
        for(int j = -r; j <= r; j++) {
            if(std::abs(i+j) == r) {
                float neighbourValue = grid.getCell(
                                        std::clamp(cell.x + i, 0, gridRes.x - 1), 
                                        std::clamp(cell.y + j, 0, gridRes.y - 1)
                                    );
                result += neighbourValue;
            }
        }
    }

    result = (result - center * 4) / (cellSize * cellSize);

    return result;
}

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity) {
    // Computes the Temperature diffusion of 1 timestep of a grid
    // Returns a Grid with the new Temperature values
    const Grid& current = grid;
    Vector2i gridRes = {current.getWidth(), current.getHeight()};
    Grid next(gridRes.x, gridRes.y);

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            Vector2i currCell = {i, j}; 
            float diffusion = Laplacian(currCell, current);
            float temp = current.getCell(i, j);
            // Diffusion equation
            float nextTemp = temp + timestep * diffusivity * diffusion;
            next.setCell(i, j, nextTemp);
        }
    }

    return next;
}

Grid Advect(const Grid& grid, float timestep, const VectorField2& velField) {
    // Displace the volume field into a new pos
    Vector2i gridRes = { grid.getWidth() , grid.getHeight() };
    Grid newGrid(gridRes.x, gridRes.y);

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            Vector2i iPos = { i , j };
            Vector2f pos = static_cast <Vector2f> (iPos);
            Vector2f vel = { velField.u.getCell(i, j) , velField.v.getCell(i, j) };
            Vector2f startpos = pos - vel * timestep;
            if((startpos.x >= 0 && startpos.x < gridRes.x) && (startpos.y >= 0 && startpos.y < gridRes.y)) {
                newGrid.setCell(i, j, BiLerp(grid, startpos));
            }
        }
    }

    return newGrid;
}

VectorField2 VortexVelField(const Grid& grid, float speed_factor) {
    Grid u = grid;
    Grid v = grid;
    Vector2i gridRes = {grid.getWidth() , grid.getHeight()};
    Vector2i center = { gridRes.x/2 , gridRes.y/2 };
    
    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            Vector2i pos = { i , j };
            Vector2i r = pos - center;
            Vector2i iTarget = { -r.y , r.x }; // Rotating of 90 degrees
            Vector2f target = static_cast <Vector2f> (iTarget);
            // Speed Factor is in radians /s
            target = target * speed_factor * ( r.length() * 0.05 ); //! Temporary
            u.setCell(i, j, target.x);
            v.setCell(i, j, target.y);
            }
        }
        
    VectorField2 velField = { u , v };
    return velField;
}
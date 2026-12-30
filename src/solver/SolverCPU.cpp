#include <cmath>
#include <algorithm>
#include <iostream>
#include "solver/SolverCPU.h"
#include "core/structs.h"
#include "core/maths.h"

float Laplacian(const Vector2i& cell, const Grid& grid, const Grid& collider) {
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
                Vector2i pos = {std::clamp(cell.x + i, 0, gridRes.x - 1), 
                                std::clamp(cell.y + j, 0, gridRes.y - 1)};
                float neighbourValue = grid.getCell(pos.x , pos.y);
                if (collider.getCell(pos.x , pos.y) == 1.0f) {
                    neighbourValue = center;
                }
                result += neighbourValue;
            }
        }
    }

    result = (result - center * 4) / (cellSize * cellSize);

    return result;
}

Grid TemperatureCompute(const Grid& grid, float timestep, float diffusivity, const Grid& collider) {
    // Computes the Temperature diffusion of 1 timestep of a grid
    // Returns a Grid with the new Temperature values
    const Grid& current = grid;
    Vector2i gridRes = {current.getWidth(), current.getHeight()};
    Grid next(gridRes.x, gridRes.y);

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            if (collider.getCell( i , j ) == 1.0f) {
                next.setCell( i , j ,0.0f);
                continue;
            }
            Vector2i currCell = {i, j}; 
            float diffusion = Laplacian(currCell, current, collider);
            float temp = current.getCell(i, j);
            // Diffusion equation
            float nextTemp = temp + timestep * diffusivity * diffusion;
            next.setCell(i, j, nextTemp);
        }
    }

    return next;
}

Grid Advect(const Grid& grid, float timestep, const VectorField2& velField, const Grid& collider) {
    // Displace the volume field into a new pos
    Vector2i gridRes = { grid.getWidth() , grid.getHeight() };
    Grid newGrid(gridRes.x, gridRes.y);

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            Vector2i iPos = { i , j };
            Vector2f pos = static_cast <Vector2f> (iPos);
            Vector2f vel = { SpeedAt(pos , velField) };
            Vector2f startpos = pos - vel * timestep;
            if (collider.getCell( i , j ) == 1.0f) {
                continue;
            }
            if((startpos.x >= 0 && startpos.x < gridRes.x) && (startpos.y >= 0 && startpos.y < gridRes.y)) {
                newGrid.setCell(i, j, BiLerp(grid, startpos));
            }
        }
    }

    return newGrid;
}

Grid MeasureDivergence(const VectorField2& vel, const Grid& grid) {
    const Grid& u = vel.u;
    const Grid& v = vel.v;
    Vector2i gridRes = {grid.getWidth() , grid.getHeight()};
    Grid divergence(grid.getWidth(), grid.getHeight());

    for(int i = 0; i < gridRes.x; i++) {
        for(int j = 0; j < gridRes.y; j++) {
            // Measure of the divergence of UV grid at i j
            float div = u.getCell(i+1, j) - u.getCell(i, j) + v.getCell(i, j+1) - v.getCell(i, j);
            divergence.setCell(i, j, div);
        }
    }

    return divergence;
}

Grid GaussSeidelPressure(const Grid& divergence, int iterations, const Grid& collider) {
    // Returns a pressure grid such as { Laplacian(pressure) = divergence } for each cell
    // Gauss-Seidel method : updates the values as the sweep is done
    Grid pressure(divergence.getWidth() , divergence.getHeight());
    Vector2i gridRes = {pressure.getWidth() , pressure.getHeight()};

    for(int iter = 0; iter < iterations; iter++) {
        for(int i = 0; i < gridRes.x; i++) {
            for(int j = 0; j < gridRes.y; j++) {
                // 1. Find the gap between Laplacian(p) and div
                float gap = Laplacian({ i , j }, pressure, collider) - divergence.getCell( i , j );
                // 2. Divide the gap by the num of neighbours Laplacian is watching (here 4)
                float correction = pressure.getCell( i , j ) + gap / 4;
                pressure.setCell( i , j , correction);
            }
        }
    }

    return pressure;
}

Grid JacobiPressure(const Grid& divergence, int iterations, const Grid& collider) {
    // Returns a pressure grid such as { Laplacian(pressure) = divergence } for each cell
    // Gauss-Seidel method : updates the values as the sweep is done
    Grid pressure(divergence.getWidth() , divergence.getHeight());
    Vector2i gridRes = {pressure.getWidth() , pressure.getHeight()};
    Grid buffer(gridRes.x, gridRes.y);

    for(int iter = 0; iter < iterations; iter++) {
        for(int i = 0; i < gridRes.x; i++) {
            for(int j = 0; j < gridRes.y; j++) {
                // 1. Find the gap between Laplacian(p) and div
                float gap = Laplacian({ i , j }, pressure, collider) - divergence.getCell( i , j );
                // 2. Divide the gap by the num of neighbours Laplacian is watching (here 4)
                float correction = pressure.getCell( i , j ) + gap / 4;
                buffer.setCell( i , j , correction);
            }
        }
        std::swap(pressure, buffer);
    }

    return pressure;
}

void UpdateVel(const Grid& pressure, VectorField2& vel, const Grid& collider) {
    // Takes in the computed pressure grid & Updates the input velocity vector field
    Grid& u = vel.u;
    Grid& v = vel.v;
    Vector2i gridRes = {pressure.getWidth() , pressure.getHeight()};

    for(int i = 1; i < u.getWidth()-1; i++) {
        for(int j = 0; j < u.getHeight(); j++) {
            if (collider.getCell(i , j) == 0.0f && collider.getCell(i - 1, j) == 0.0f) {
                // u(i , j) is the face to the left of p(i , j) 
                float gradient = pressure.getCell(i , j) - pressure.getCell(i - 1 , j);
                float newvel = u.getCell(i, j) - gradient;
                u.setCell(i, j, newvel);
            }
        }
    }

    for(int i = 0; i < v.getWidth(); i++) {
        for(int j = 1; j < v.getHeight()-1; j++) {
            if (collider.getCell(i , j) == 0.0f && collider.getCell(i , j - 1) == 0.0f) {
                // v(i , j) is the face to the left of p(i , j) 
                float gradient = pressure.getCell(i , j) - pressure.getCell(i , j - 1);
                float newvel = v.getCell(i, j) - gradient;
                v.setCell(i, j, newvel);
            }
        }
    }
}

void ProjectVel(VectorField2& vel, const Grid& grid, int iterations, bool gaussSeidel, const Grid& collider) {
    // The whole projection step
    Grid& u = vel.u;
    Grid& v = vel.v;
    Grid pressure;

    for (int j = 0; j < u.getHeight(); j++) {
        u.setCell(0, j, 0.0f);
        u.setCell(u.getWidth()-1, j, 0.0f);
    }
    for (int i = 0; i < v.getWidth(); i++) {   
        v.setCell(i, 0, 0.0f);
        v.setCell(i, v.getHeight()-1, 0.0f);
    }

    Grid divergence = MeasureDivergence(vel, grid);
    // float maxdiv = divergence.getMaxAbs();

    if (gaussSeidel) {
        pressure = GaussSeidelPressure(divergence, iterations, collider);
    }
    else {
        pressure = JacobiPressure(divergence, iterations, collider);
    }

    UpdateVel(pressure, vel, collider);
    // Grid measure = MeasureDivergence(vel, pressure);
    // float solveddiv = measure.getMaxAbs();
    // std::cout << "Div: " << maxdiv << '\n';
    // std::cout << "Solved: " << solveddiv << '\n'; 
}

VectorField2 TransportVel(const VectorField2& vel, float timestep) {
    Grid u = vel.u;
    Grid v = vel.v;
    Grid newU(u.getWidth(), u.getHeight());
    Grid newV(v.getWidth(), v.getHeight());

    for(int i = 1; i < u.getWidth()-1; i++) {
        for(int j = 0; j < u.getHeight(); j++) {
            Vector2f pos = { i - 0.5, j };
            Vector2f speed = SpeedAt(pos, vel);
            // Find the startpos of the fluid
            Vector2f startPos = pos - speed * timestep;
            float newVal = BiLerp(u, {startPos.x + 0.5 , startPos.y});
            newU.setCell(i, j, newVal);   
        }
    }

    for(int i = 0; i < v.getWidth(); i++) {
        for(int j = 1; j < v.getHeight()-1; j++) {
            Vector2f pos = { i , j - 0.5 };
            Vector2f speed = SpeedAt(pos, vel);
            // Find the startpos of the fluid
            Vector2f startPos = pos - speed * timestep;
            float newVal = BiLerp(v, {startPos.x , startPos.y + 0.5});
            newV.setCell(i, j, newVal); 
        }
    }
    VectorField2 newVel = { newU , newV };

    return newVel;
}

void CollSpeed(Grid collider, VectorField2& vel) {
    Grid& u = vel.u;
    Grid& v = vel.v;

    for(int i = 1; i < u.getWidth()-1; i++) {
        for(int j = 0; j < u.getHeight(); j++) {
            if (collider.getCell(i , j) == 1 || collider.getCell(i - 1, j) == 1) {
                u.setCell(i , j, 0.0f);
                // u.setCell(i + 1, j, 0.0f);
            }
        }
    }

    for(int i = 0; i < v.getWidth(); i++) {
        for(int j = 1; j < v.getHeight()-1; j++) {
            if (collider.getCell(i , j) == 1 || collider.getCell(i , j - 1)) {
                v.setCell(i , j, 0.0f);
                // v.setCell(i , j + 1, 0.0f);
            }
        }
    }
}
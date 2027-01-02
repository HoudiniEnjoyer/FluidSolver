#include <CL/opencl.hpp>
#include <iostream>
#include <cstdlib>
#include "opencl/CLhelper.h"
#include "solver/SolverGPU.h"
#include "solver/SolverCPU.h"
#include "core/Grid.h"
#include "core/structs.h"
#include "core/maths.h"
#include "tests.h"
#include "core/inputs.h"
#include "render/Window.h"



int GPUtempDiff() {

    // * Init values
    float upres = 0.5;
    int gridResX = 16 * upres;
    int gridResY = 9 * upres;
    int fps = 24;
    float dt = 1.0f/fps;
    float diffusivity = 0.1f;
    float speed_factor = 0.01f;
    Grid density(gridResX, gridResY);
    RandCells(density);

    // VectorField2 vel = VortexVelField(density, speed_factor);

    Grid collider(gridResX, gridResY);

    // * CPU Diff
    Grid temperature = TemperatureCompute(density, dt, diffusivity, collider);
    // std::swap(density, temperature);

    // * GPU Diff
    SolverGPU GPUgrid("SolverGPU.cl", density, collider);

    Grid gpuDens = GPUgrid.TemperatureCompute(density, dt, diffusivity, collider);

    if (gpuDens.getMaxAbs() - temperature.getMaxAbs() <= 1e-6 && gpuDens.getMaxAbs() - temperature.getMaxAbs() >= 0-1e-6) {
        std::cout << "O - [PASSED] ---> GPU vs CPU temp diff" << '\n';
        return 0;
    }
    else {
        std::cout << "X - [FAILED] ---> GPU vs CPU temp diff" << '\n';
        return 1;
    }
}

int GPUdivergence() {

    // * Init values
    float upres = 0.5;
    int gridResX = 16 * upres;
    int gridResY = 9 * upres;
    int fps = 24;
    float dt = 1.0f/fps;
    float diffusivity = 0.1f;
    float speed_factor = 0.01f;
    Grid density(gridResX, gridResY);
    Grid u(gridResX+1, gridResY);
    Grid v(gridResX, gridResY+1);

    RandCells(u);
    RandCells(v);

    VectorField2 vel = {u , v};

    Grid collider(gridResX, gridResY);

    // * CPU Div
    Grid cpuDiv = MeasureDivergence(vel, density);
    // std::swap(density, temperature);

    // * GPU Div
    SolverGPU GPUgrid("SolverGPU.cl", density, collider);

    Grid gpuDiv = GPUgrid.MeasureDivergence(vel);

    for (int i = 0; i < gridResX; i++) {
        for (int j = 0; j < gridResY; j++) {
            if (gpuDiv.getCell(i , j) - cpuDiv.getCell(i, j) <= 1e-5 && gpuDiv.getCell(i , j) - cpuDiv.getCell(i, j) >= 0-1e-5) {
            continue;
            } else {
                return 1;
            }
        }
    }
    return 0;
}

int GPUpressure() {

    // * Init values
    float upres = 0.5;
    int gridResX = 16 * upres;
    int gridResY = 9 * upres;
    int fps = 24;
    float dt = 1.0f/fps;
    float diffusivity = 0.1f;
    float speed_factor = 0.01f;
    Grid density(gridResX, gridResY);
    Grid u(gridResX+1, gridResY);
    Grid v(gridResX, gridResY+1);

    RandCells(u);
    RandCells(v);

    VectorField2 vel = {u , v};

    Grid collider(gridResX, gridResY);

    // * CPU Pressure
    Grid cpuDiv = MeasureDivergence(vel, density);
    // std::swap(density, temperature);
    Grid cpuPressure = JacobiPressure(cpuDiv, 10, collider);

    // * GPU Div
    SolverGPU GPUgrid("SolverGPU.cl", density, collider);

    Grid gpuDiv = GPUgrid.MeasureDivergence(vel);
    Grid gpuPressure = GPUgrid.JacobiPressure(10);

    for (int i = 0; i < gridResX; i++) {
        for (int j = 0; j < gridResY; j++) {
            if (gpuPressure.getCell(i , j) - cpuPressure.getCell(i, j) <= 1e-5 && gpuPressure.getCell(i , j) - cpuPressure.getCell(i, j) >= 0-1e-5) {
            continue;
            } else {
                return 1;
            }
        }
    }
    return 0;
}

void RandCells(Grid& grid) {
    Vector2i gridRes = {grid.getWidth() , grid.getHeight()};

    srand(time(0));

    for (int i = 0; i < gridRes.x; i++) {
        for (int j = 0; j < gridRes.y; j++) {
            float randVal = static_cast<float>(std::rand()) / RAND_MAX;
            grid.setCell(i, j, randVal);
        }
    }
}
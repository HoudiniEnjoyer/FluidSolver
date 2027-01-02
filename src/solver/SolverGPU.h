#pragma once

#include "core/Grid.h"
#include "core/structs.h"
#include <CL/opencl.hpp>

class SolverGPU {
    private: 

    int nx;
    int ny;
    cl::Program program;
    cl::Context context;
    cl::CommandQueue queue;
    cl::Kernel temperatureCompute;
    cl::Kernel measureDivergence;
    cl::Kernel jacobiPressure;
    cl::Buffer densityCurr;
    cl::Buffer densityNext;
    cl::Buffer collider;
    cl::Buffer u;
    cl::Buffer v;
    cl::Buffer divergence;
    cl::Buffer pressure;
    
    public:

    SolverGPU(std::string file, const Grid& grid, const Grid& collider);

    Grid TemperatureCompute(const Grid& temp, float timestep, float diffusivity, const Grid& collider);

    Grid MeasureDivergence(const VectorField2& vel);

    Grid JacobiPressure(int iterations);
};


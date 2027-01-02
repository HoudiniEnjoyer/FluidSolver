#include "SolverGPU.h"
#include "opencl/CLhelper.h"

// * Constructor

SolverGPU::SolverGPU(std::string file, const Grid& grid, const Grid& collider){   

    this->nx = grid.getWidth();
    this->ny = grid.getHeight();
    this->program = CreateProgram(KERNEL_DIR + file);
    this->context =  program.getInfo<CL_PROGRAM_CONTEXT>();
    std::vector<cl::Device> devices = context.getInfo<CL_CONTEXT_DEVICES>();
    cl::Device& device = devices.front();
    this->queue = cl::CommandQueue(this->context, device);
    this->temperatureCompute = cl::Kernel(program, "TemperatureCompute");
    this->measureDivergence = cl::Kernel(program, "MeasureDivergence");
    this->jacobiPressure = cl::Kernel(program, "JacobiPressure");
    this->densityCurr = cl::Buffer(context, CL_MEM_READ_WRITE, sizeof(float) * nx * ny);
    this->densityNext = cl::Buffer(context, CL_MEM_READ_WRITE, sizeof(float) * nx * ny);
    this->collider = cl::Buffer(context, CL_MEM_READ_ONLY | CL_MEM_HOST_WRITE_ONLY, sizeof(float) * collider.getWidth() * collider.getHeight());
    this->u = cl::Buffer(context, CL_MEM_READ_WRITE, sizeof(float) * (nx+1) * ny);
    this->v = cl::Buffer(context, CL_MEM_READ_WRITE, sizeof(float) * nx * (ny+1));
    this->divergence = cl::Buffer(context, CL_MEM_READ_WRITE | CL_MEM_HOST_READ_ONLY, sizeof(float) * nx * ny);
    this->pressure = cl::Buffer(context, CL_MEM_READ_WRITE | CL_MEM_HOST_READ_ONLY, sizeof(float) * nx * ny);
}


// * Methods

Grid SolverGPU::TemperatureCompute(const Grid& temp, float timestep, float diffusivity, const Grid& coll) {
    
    queue.enqueueWriteBuffer(densityCurr, CL_TRUE, 0, sizeof(float) * nx * ny, temp.getValues().data());
    queue.enqueueWriteBuffer(collider, CL_TRUE, 0, sizeof(float) * coll.getWidth() * coll.getHeight(), coll.getValues().data());
    temperatureCompute.setArg(0, densityCurr);
    temperatureCompute.setArg(1, densityNext);
    temperatureCompute.setArg(2, timestep);
    temperatureCompute.setArg(3, diffusivity);
    temperatureCompute.setArg(4, collider);
    queue.enqueueNDRangeKernel(temperatureCompute, cl::NullRange, cl::NDRange(nx, ny));

    std::vector<float> readBuf(nx * ny);

    queue.enqueueReadBuffer(densityNext, CL_TRUE, 0, sizeof(float) * nx * ny, readBuf.data());

    Grid returnGrid(nx, ny);
    returnGrid.setValues(readBuf);

    return returnGrid;
}

Grid SolverGPU::MeasureDivergence(const VectorField2& vel) {
    const Grid& velU = vel.u;
    const Grid& velV = vel.v;

    queue.enqueueWriteBuffer(u, CL_TRUE, 0, sizeof(float) * (nx+1) * ny, velU.getValues().data());
    queue.enqueueWriteBuffer(v, CL_TRUE, 0, sizeof(float) * nx * (ny+1), velV.getValues().data());

    measureDivergence.setArg(0, u);
    measureDivergence.setArg(1, v);
    measureDivergence.setArg(2, divergence);

    queue.enqueueNDRangeKernel(measureDivergence, cl::NullRange, cl::NDRange(nx, ny));

    std::vector<float> readBuf(nx * ny);

    queue.enqueueReadBuffer(divergence, CL_TRUE, 0, sizeof(float) * nx * ny, readBuf.data());

    Grid returnGrid(nx, ny);
    returnGrid.setValues(readBuf);

    return returnGrid;
}

Grid SolverGPU::JacobiPressure(int iterations) {

    queue.enqueueFillBuffer(pressure, 0.0f, 0, sizeof(float) * nx * ny);

    cl::Buffer tempBuf(context, CL_MEM_READ_WRITE, sizeof(float) * nx * ny);
    jacobiPressure.setArg(0, divergence);
    jacobiPressure.setArg(1, pressure);
    jacobiPressure.setArg(2, collider);
    jacobiPressure.setArg(3, tempBuf);


    for (int i = 0; i < iterations; i++) {
        queue.enqueueNDRangeKernel(jacobiPressure, cl::NullRange, cl::NDRange(nx, ny));
        std::swap(pressure, tempBuf);
        jacobiPressure.setArg(1, pressure);
        jacobiPressure.setArg(3, tempBuf);
    }

    std::vector<float> readBuf(nx * ny);

    queue.enqueueReadBuffer(pressure, CL_TRUE, 0, sizeof(float) * nx * ny, readBuf.data());

    Grid returnGrid(nx, ny);
    returnGrid.setValues(readBuf);

    return returnGrid;
}
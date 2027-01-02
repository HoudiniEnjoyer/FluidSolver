#include <CL/opencl.hpp>
#include <iostream>
#include "opencl/CLhelper.h"
#include <array>

int main() {

    cl::Program program = CreateProgram(KERNEL_DIR "Process2dArray.cl");
    cl::Context context = program.getInfo<CL_PROGRAM_CONTEXT>();
    std::vector<cl::Device> devices = context.getInfo<CL_CONTEXT_DEVICES>();
    cl::Device& device = devices.front();

    // int array[3][2]
    const int numRows = 3;
    const int numCols = 2;
    const int count = numRows * numCols;
    std::array<std::array<int, numCols>, numRows> array = {{{1 , 1} , {2 , 2} , {3 , 3}}};

    cl::Buffer buf(context, CL_MEM_READ_WRITE | CL_MEM_HOST_READ_ONLY | CL_MEM_COPY_HOST_PTR, sizeof(int) * count, array.data());
    cl::Kernel kernel(program, "Process2dArray");
    kernel.setArg(0, buf);

    cl::CommandQueue queue(context, device);
    queue.enqueueNDRangeKernel(kernel, cl::NullRange, cl::NDRange(numCols, numRows));
    queue.enqueueReadBuffer(buf, CL_TRUE, 0, sizeof(int) * count, array.data() );

    cl::finish();

    std::cin.get();
    return 0;
}
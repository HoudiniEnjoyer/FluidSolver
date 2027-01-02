#include <CL/opencl.hpp>
#include <iostream>
#include "opencl/CLhelper.h"

int main() {

    cl::Program program = CreateProgram(KERNEL_DIR "ProcessArray.cl");
    cl::Context context = program.getInfo<CL_PROGRAM_CONTEXT>();
    std::vector<cl::Device> devices = context.getInfo<CL_CONTEXT_DEVICES>();
    cl::Device& device = devices.front();

    std::vector<int> vec(1024);
    // std::fill(vec.begin(), vec.end(), 1);

    cl_int err;
    cl::Buffer inBuf(context, CL_MEM_READ_ONLY | CL_MEM_HOST_NO_ACCESS | CL_MEM_COPY_HOST_PTR, sizeof(int) * vec.size(), vec.data(), &err);
    cl::Buffer outBuf(context, CL_MEM_WRITE_ONLY | CL_MEM_HOST_READ_ONLY, sizeof(int) * vec.size(), nullptr, &err);
    cl::Kernel kernel(program, "ProcessArray");
    err = kernel.setArg(0, inBuf);
    err = kernel.setArg(1, outBuf);

    cl::CommandQueue queue(context, device);
    err = queue.enqueueFillBuffer(inBuf, 3, sizeof(int) * 10, sizeof(int) * (vec.size() - 10));
    queue.enqueueNDRangeKernel(kernel, cl::NullRange, cl::NDRange(vec.size()));
    queue.enqueueReadBuffer(outBuf, CL_FALSE, 0, sizeof(int) * vec.size(), vec.data());

    cl::finish();

    std::cin.get();
    return 0;
}
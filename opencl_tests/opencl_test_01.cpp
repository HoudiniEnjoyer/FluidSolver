#define CL_HPP_TARGET_OPENCL_VERSION 200
// * OpenCL errors throw a cl::Error instead of being silently returned
#define CL_HPP_ENABLE_EXCEPTIONS

#include <CL/opencl.hpp>   // * The C++ bindings of OpenCL
#include <fstream>         //  To read the .cl file
#include <iostream>        
#include <iterator>        //  For std::istreambuf_iterator
#include <string>          
#include <vector>          


// ! This is a Host code for OpenCL code

int main() {

    // * Everything that can throw an OpenCL error goes in here
    try {

        // * A platform = one OpenCL implementation (one per vendor driver)
        std::vector<cl::Platform> platforms;

        cl::Platform::get(&platforms);

        // * A device = a piece of hardware of a platform
        std::vector<cl::Device> devices;

        // Ask the first platform for its GPUs (throws if there is none)
        platforms.front().getDevices(CL_DEVICE_TYPE_GPU, &devices);

        // Keep the first GPU
        cl::Device device = devices.front();


        // ! The context owns the OpenCL objects (program, buffers, queue)
        cl::Context context(device);

        // * The queue is how I send commands to the device
        cl::CommandQueue queue(context, device);

        //  Open the kernel file, KERNEL_DIR comes from CMake
        std::ifstream file(KERNEL_DIR "HelloWorld.cl");

        //  A missing file does not throw, so I check it myself
        if (!file) {
            //  Say what went wrong
            std::cerr << "Cannot open HelloWorld.cl\n";
            //  Stop with an error code
            return 1;
        }

        // * Read the whole file into a string
        std::string src(std::istreambuf_iterator<char>(file), {}); // ! OpenCL ne sait pas ouvrir de fichiers

        // ! A program = the source code of one or several kernels
        // src = the source file converted to a string
        // context = contains the openCL objects
        cl::Program program(context, src);


        // * The kernel is compiled now, at runtime, by the GPU driver
        try {
            // ! Compiles the kernels of the .cl file in the cl::Program object
            program.build("-cl-std=CL1.2");
        } catch (const cl::Error&) {
            //  If it fails, print the compiler messages
            std::cerr << program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(device) << '\n';
            //  Stop with an error code
            return 1;
        }

        // * Pick one kernel of the program, by its function name
        cl::Kernel kernel(program, "HelloWorld");

        // * Host memory that will receive the result
        char buf[16] = {};

        // * Device memory: the kernel only writes it, the host (the C++ program) only reads it
        cl::Buffer memBuf(context, CL_MEM_WRITE_ONLY | CL_MEM_HOST_READ_ONLY, sizeof(buf));

        //  Argument 0 of the kernel is now this buffer ---- 0 is the position of the argument
        kernel.setArg(0, memBuf);

        // * Run the kernel with N work-item (replaces enqueueTask)
        queue.enqueueNDRangeKernel(kernel, cl::NullRange, cl::NDRange(6));
        // * Copy device -> host, CL_TRUE = wait until the copy is done
        queue.enqueueReadBuffer(memBuf, CL_TRUE, 0, sizeof(buf), buf);

        //  Print the GPU name and the result
        std::cout << device.getInfo<CL_DEVICE_NAME>() << " : " << buf << '\n';
    } 
    catch (const cl::Error& e) {
        //  what() = the function that failed, err() = the error code
        std::cerr << e.what() << " (" << e.err() << ")\n";
        //  Stop with an error code
        return 1;
    }

    //  Wait for Enter before closing
    std::cin.get();

    return 0;
}
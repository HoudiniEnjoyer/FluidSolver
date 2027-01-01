#define CL_HPP_TARGET_OPENCL_VERSION 200
#define CL_HPP_ENABLE_EXCEPTIONS

#include <fstream>         //  To read the .cl file
#include <iostream>        
#include <iterator>        //  For std::istreambuf_iterator
#include <string>       
#include <vector>
#include "CLhelper.h"

cl::Program CreateProgram(const std::string& kernelFile){
    try {
        std::vector<cl::Platform> platforms;

        cl::Platform::get(&platforms);

        std::vector<cl::Device> devices;

        platforms.front().getDevices(CL_DEVICE_TYPE_GPU, &devices);

        cl::Device device = devices.front();


        cl::Context context(device);

        cl::CommandQueue queue(context, device);

        std::ifstream file(kernelFile);

        std::string src(std::istreambuf_iterator<char>(file), {});


        cl::Program program(context, src);


        try {
            program.build("-cl-std=CL1.2");
            return program;

        } catch (const cl::Error&) {
            //  If it fails, print the compiler messages
            std::cerr << program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(device) << '\n';
            //  Stop with an error code
        }
    }
    catch (const cl::Error& e) {
        //  what() = the function that failed, err() = the error code
        std::cerr << e.what() << " (" << e.err() << ")\n";
        //  Stop with an error code
    }
}

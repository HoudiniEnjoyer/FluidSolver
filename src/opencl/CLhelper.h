#pragma once

#include <CL/opencl.hpp>

cl::Program CreateProgram(const std::string& kernelFile);
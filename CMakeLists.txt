cmake_minimum_required(VERSION 3.23)

project(FluidSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

find_package(OpenCL REQUIRED)

add_executable(RunFluidSolver)

add_executable(TestOpenCL)

target_link_libraries(RunFluidSolver
    PRIVATE
    raylib
    OpenCL::OpenCL
)

target_link_libraries(TestOpenCL
    PRIVATE
    raylib
    OpenCL::OpenCL
)

target_include_directories(RunFluidSolver
    PRIVATE 
    src/
)

target_include_directories(TestOpenCL
    PRIVATE 
    src/
)

target_sources(RunFluidSolver
    PRIVATE
    src/main.cpp
    src/solver/SolverCPU.cpp
    src/core/Grid.cpp
    src/core/maths.cpp
    src/core/inputs.cpp
    src/core/structs.cpp
    src/render/Window.cpp
    src/render/Renderer.cpp
    src/opencl/CLhelper.cpp
    src/solver/SolverGPU.cpp
)

target_sources(TestOpenCL
    PRIVATE
    opencl_tests/tests.cpp
    opencl_tests/main.cpp
    # opencl_tests/array.cpp
    # opencl_tests/2dArray.cpp
    src/opencl/CLhelper.cpp
    src/solver/SolverCPU.cpp
    src/solver/SolverGPU.cpp
    src/core/Grid.cpp
    src/core/maths.cpp
    src/core/structs.cpp
    src/core/inputs.cpp
    src/render/Window.cpp
)

target_compile_definitions(RunFluidSolver 
    PRIVATE 
    KERNEL_DIR="${CMAKE_SOURCE_DIR}/src/kernels/"
    CL_HPP_ENABLE_EXCEPTIONS
    CL_HPP_TARGET_OPENCL_VERSION=200
)

target_compile_definitions(TestOpenCL 
    PRIVATE 
    KERNEL_DIR="${CMAKE_SOURCE_DIR}/src/kernels/"
    CL_HPP_ENABLE_EXCEPTIONS
    CL_HPP_TARGET_OPENCL_VERSION=200
)
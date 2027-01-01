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
    # OpenCL::OpenCL
)

target_link_libraries(TestOpenCL
    PRIVATE
    OpenCL::OpenCL
)

target_include_directories(RunFluidSolver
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
    src/render/Window.cpp
    src/render/Renderer.cpp
    src/core/structs.cpp
)

target_sources(TestOpenCL
    PRIVATE
    opencl_tests/CLhelper.cpp
    opencl_tests/array.cpp
)

target_compile_definitions(TestOpenCL 
    PRIVATE 
    KERNEL_DIR="${CMAKE_SOURCE_DIR}/opencl_tests/"
)
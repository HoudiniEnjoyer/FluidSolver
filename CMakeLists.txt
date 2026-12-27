cmake_minimum_required(VERSION 3.23)

project(FluidSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(RunFluidSolver)

target_link_libraries(RunFluidSolver
    PRIVATE
    raylib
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
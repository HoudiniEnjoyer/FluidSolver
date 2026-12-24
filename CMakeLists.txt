cmake_minimum_required(VERSION 3.23)

project(FluidSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(RunFluidSolver)

target_include_directories(RunFluidSolver
    PRIVATE 
    src/
)

target_sources(RunFluidSolver
    PRIVATE
    src/main.cpp
    src/solver/helloworld.cpp
)
cmake_minimum_required(VERSION 4.5.2)

project(FluidSolver)

add_executable(RunFluidSolver)

target_sources(RunFluidSolver
    PRIVATE
    src/main.cpp
)
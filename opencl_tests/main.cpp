#include "tests.h"
#include <iostream>

int main() {

    int testGPUtemperature = GPUtempDiff();

    int testGPUdiv = GPUdivergence();

    if (testGPUdiv) {
        std::cout << "X - [FAILED] ---> GPU vs CPU divergence diff" << '\n';
    } 
    else {
        std::cout << "O - [PASSED] ---> GPU vs CPU divergence diff" << '\n';
    }

    int testGPUpressure = GPUpressure();

    if (testGPUpressure) {
        std::cout << "X - [FAILED] ---> GPU vs CPU pressure diff" << '\n';
    } 
    else {
        std::cout << "O - [PASSED] ---> GPU vs CPU pressure diff" << '\n';
    }

    return 0;
}
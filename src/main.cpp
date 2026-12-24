#include <raylib.h>
#include <iostream>
#include "display/Window.h"
#include "solver/Grid.h"

int main() {

    // Window preview(512, 512, "Preview", 24);

    Grid test(3, 4);
    test.setCell(1, 2, 5.6767);
    float value = test.getCell(1, 2);
    std::cout << value << '\n';

    // while(!preview.shouldClose()) {

    //     BeginDrawing();
    //     ClearBackground(BLACK);
    //     EndDrawing();

    // };

    return 0;
}

const std::vector<float> GridGradient(std::vector<float>) {
    
}
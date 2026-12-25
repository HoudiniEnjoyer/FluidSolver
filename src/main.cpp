#include <raylib.h>
#include <iostream>
#include <algorithm>
#include "display/Window.h"
#include "solver/Grid.h"

void GridGradient(Grid& grid);

std::vector<Color> ConvertGridRGB(Grid& grid);

int main() {

    int resolutionX = 1040;
    int resolutionY = 720;
    Window preview(resolutionX, resolutionY, "Preview", 24);

    Grid gradient(resolutionX, resolutionY);
    GridGradient(gradient);
    std::vector<Color> displayGradient = ConvertGridRGB(gradient);
    // float col1 = gradient.getCell(0, 0);
    // float col2 = gradient.getCell(1, 0);
    // float col3 = gradient.getCell(2, 0);
    // float col4 = gradient.getCell(3, 0);
    // std::cout << col1 << " ";
    // std::cout << col2 << " ";
    // std::cout << col3 << " ";
    // std::cout << col4 << " ";
    Image img = GenImageColor(resolutionX, resolutionY, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);

    while(!preview.shouldClose()) {

        UpdateTexture(tex, displayGradient.data());
        BeginDrawing();
        DrawTexturePro(tex, {0, 0, resolutionX, resolutionY}, {0, 0, resolutionX, resolutionY}, {0,0}, 0, WHITE);
        // ClearBackground(BLACK);
        EndDrawing();

    };
    UnloadTexture(tex);

    return 0;
}

void GridGradient(Grid& grid) {

    int width = grid.getWidth();
    int height = grid.getHeight();
    float value = 0.0f;

    for(float i = 0; i < width; i++) {
        value = i/(width-1);
        for(int j = 0; j < height; j++) {
            grid.setCell(i, j, value);
            // std::cout << grid.getCell(i, j) << '\n';
        }
    }
}

std::vector<Color> ConvertGridRGB(Grid& grid) {

    int nColumns = grid.getWidth();
    int nRows = grid.getHeight();
    std::vector<Color> colors;
    Color color;

    for(int row = 0; row < nRows; row++) {
        for(int col = 0; col < nColumns; col++) {
            // Convert a float 0-1 value into a 0-255 r g b a value | float -> Color
            float gridValue = std::clamp(grid.getCell(col, row), 0.0f, 1.0f);
            unsigned char rgbValue = static_cast<unsigned char>(gridValue * 255);
            color = {rgbValue, rgbValue, rgbValue, 255};
            colors.push_back(color);
            
        }
    }

    return colors;
}

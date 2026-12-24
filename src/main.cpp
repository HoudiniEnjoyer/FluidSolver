#include <raylib.h>
#include "display/Window.h"
#include "solver/helloworld.h"

int main() {

    Window preview(512, 512, "Preview", 24);

    while(!preview.shouldClose()) {

        BeginDrawing();
        ClearBackground(BLACK);
        EndDrawing();

    };

    return 0;
}
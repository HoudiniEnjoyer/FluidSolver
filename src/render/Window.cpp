#include <raylib.h>
#include <string>
#include "Window.h"

Window::Window(int width, int height, const std::string &name,
        int fps) {

    this->width = width;
    this->height = height;
    this->name = name;
    this->fps = fps;

        InitWindow(width, height, name.c_str());
        SetTargetFPS(fps);
    }

Window::~Window() {
    CloseWindow();
}

int Window::getWidth() const {
    return this->width;
}

int Window::getHeight() const {
    return this->height;
}

bool Window::shouldClose() const {
    return WindowShouldClose();
}
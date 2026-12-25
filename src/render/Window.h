#pragma once
#include <string>

class Window {
    private:
        int width;
        int height;
        std::string name;
        int fps;

    public:
        Window(int width, int height, const std::string &name,
            int fps);

        //* Copy constructor
        Window(const Window &object) = delete;

        ~Window();
        
        // Overload of '=' operator (operator=() function)
        Window& operator=(const Window &object) = delete;

        bool shouldClose() const;
};

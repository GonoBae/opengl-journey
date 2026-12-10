#include <GLFW/glfw3.h>
#include <iostream>

#include "Window.h"

int main()
{
    if(!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    {
        Window window(800, 600, "04 Renderer Structure");

        while (!window.shouldClose())
        {
            glfwWaitEvents();
        }
    }

    glfwTerminate();
    return 0;
}
#include "Window.h"
#include <GLFW/glfw3.h>
#include <stdexcept>

Window::Window(int width, int height, const char *title)
{
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

// OpenGL에서 더 이상 권장하지 않는 예전 기능 빼기
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    // 일반창 , 자원 공유 X
    handle = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if(!handle)
    {
        throw std::runtime_error("Failed to create GLFW window");
    }

    // 현재 스레드에서 사용할 컨텍스트
    glfwMakeContextCurrent(handle);
}

Window::~Window()
{
    glfwDestroyWindow(handle);
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(handle) == GLFW_TRUE;
}

void Window::swapBuffers() const
{
    glfwSwapBuffers(handle);
}

void Window::getFramebufferSize(int &width, int &height) const
{
    glfwGetFramebufferSize(handle, &width, &height);
}

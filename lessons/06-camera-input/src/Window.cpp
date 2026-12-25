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

bool Window::isKeyPressed(int key) const
{
    // 해당 키의 현재 입력 상태를 반환
    return glfwGetKey(handle, key) == GLFW_PRESS;
}

bool Window::readMouseDelta(float &dx, float &dy)
{
    const bool pressed = glfwGetMouseButton(handle, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;

    if(pressed != mouseCaptured)
    {
        mouseCaptured = pressed;

        glfwSetInputMode(handle, GLFW_CURSOR, pressed ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);

        glfwGetCursorPos(handle, &lastX, &lastY);

        return false;
    }

    if(!mouseCaptured)
    {
        return false;
    }

    double x, y;
    glfwGetCursorPos(handle, &x, &y);

    dx = static_cast<float>(x - lastX);
    dy = static_cast<float>(lastY - y);

    lastX = x;
    lastY = y;

    return true;
}

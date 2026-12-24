#pragma once

struct GLFWwindow;

class Window
{
public:
    Window(int width, int height, const char* title);
    ~Window();

    // 복사 금지
    Window(const Window&) = delete;
    // 복사 대입 금지
    Window& operator=(const Window&) = delete;

    bool shouldClose() const;
    void swapBuffers() const;
    void getFramebufferSize(int& width, int& height) const;

private:
    GLFWwindow* handle = nullptr;

};

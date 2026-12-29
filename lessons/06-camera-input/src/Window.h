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

    bool isKeyPressed(int key) const;
    bool readMouseDelta(float& dx, float& dy);

    float consumeScrollY();

private:
    GLFWwindow* handle = nullptr;
    bool mouseCaptured = false;
    double lastX = 0.0;
    double lastY = 0.0;

    float scrollY = 0.0f;

};

#ifdef __APPLE__
#define GLFW_INCLUDE_GLCOREARB
#endif

#include <GLFW/glfw3.h>
#include <iostream>

// GLFW에서 발생한 오류를 터미널에 출력합니다.
void onError(int code, const char* description)
{
    std::cerr << "GLFW error " << code << ": " << description << '\n';
}

int main()
{
    glfwSetErrorCallback(onError);

    if (!glfwInit())
    {
        return 1;
    }

    // 이후 생성할 창에 사용할 OpenGL 환경을 요청합니다.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(
        800, 600, "OpenGL Journey", nullptr, nullptr
    );

    if (!window)
    {
        glfwTerminate();
        return 1;
    }

    // 현재 스레드에서 사용할 컨텍스트를 선택합니다.
    glfwMakeContextCurrent(window);

    // 이 단계는 창 생성만 다룹니다. 배경색은 02에서 추가합니다.
    while (!glfwWindowShouldClose(window))
    {
        glfwWaitEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

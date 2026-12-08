#ifdef __APPLE__
#define GLFW_INCLUDE_GLCOREARB
#endif

#include <GLFW/glfw3.h>
#include <iostream>

void onError(int code, const char* description)
{
    std::cerr << "GLFW error " << code << ": " << description << std::endl;
}

int main()
{
    glfwSetErrorCallback(onError);

    if(!glfwInit())
    {
        return 1;
    }

    // 어떤 OpenGL 환경을 사용할지 설정
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // GLFW_OPENGL_CORE_PROFILE: 오래되어 제거된 기능을 제외한 방식
    // GLFW_OPENGL_COMPAT_PROFILE: 과거 방식의 코드도 사용할 수 있도록 호환 기능을 포함
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(
        800, 600, "OpenGL Journey", 
        nullptr, // 일반 창 모드로 생성, 모니터 지정하면 전체 화면 모드
        nullptr // 다른 창의 OpenGL 자원을 공유하지 않음 ex)컨텍스트, 텍스처 같은 일부 그래픽 자원
    );

    if(!window)
    {
        glfwTerminate();
        return 1;
    }

    /* Context = OpenGL이 그림을 그릴 때 사용하는 설정과 자원을 관리하는 실행 환경
        - 배경을 지울 때 사용할 색
        - 현재 사용하는 셰이더
        - 연결된 정점 데이터와 텍스처
        - 깊이 검사 같은 그리기 설정
    */

    // 현재 스레드에서 실행하는 OpenGL 명령은 이 창의 Context를 사용하도록 해
    glfwMakeContextCurrent(window);

    // 색상 버퍼를 지울 때 사용하는 색 -> 초기화에 사용할 색 정하기
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

    // 창을 닫으라는 요청이 없으면 반복
    while(!glfwWindowShouldClose(window))
    {
        // 앞쪽 버퍼 - 표시중, 뒤쪽 버퍼 - 작업 중

        glClear(GL_COLOR_BUFFER_BIT); // 설정된 색으로 색상 버퍼 초기화

        glfwSwapBuffers(window); // 이미 그려 둔 버퍼를 화면에 보이도록 교환

        glfwWaitEvents(); // 이벤트 기다림
    }

    glfwDestroyWindow(window); // 해당 창과 연결된 Context 제거
    glfwTerminate(); // 남아있는 GLFW 창, Context를 제거하고 GLFW가 확보한 자원 정리

    return 0;
}

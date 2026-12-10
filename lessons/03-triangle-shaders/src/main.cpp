#ifdef __APPLE__
#define GLFW_INCLUDE_GLCOREARB
#endif

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>

struct Mesh
{
    /* data */

    // 그 버퍼에서 float 3개씩 읽어 셰이더의 0번 입력에 전달하도록 설정한 VAO의 번호
    GLuint vao = 0;

    // 실제 좌표 숫자들이 들어 있는 버퍼의 번호 
    GLuint vbo = 0;
};

void onError(int code, const char* description)
{
    std::cerr << "GLFW error " << code << ": " << description << std::endl;
}

GLFWwindow* initializeWindow(int width, int height, const char* title)
{
    glfwSetErrorCallback(onError);

    if (!glfwInit())
    {
        return nullptr;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Journey", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return nullptr;
    }

    glfwMakeContextCurrent(window);

    if(!gladLoadGL(glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;

        glfwDestroyWindow(window);
        glfwTerminate();
        return nullptr;
    }

    return window;
}

void renderTarget(GLuint program, GLuint vao, int width, int height)
{
    glViewport(0, 0, width, height);

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(program);  // 이번 그리기에 사용할 셰이더 선택
    glBindVertexArray(vao); // 이번 그리기에 사용할 정점 데이터와 읽는 방식 선택

    // GL_LINE_LOOP = 선
    // GL_TRIANGLES = 내부까지 색칠
    glDrawArrays(GL_LINE_LOOP, 0, 3);   // 0번부터 정점 3개를 읽어 닫힌 선으로 그리기
}

// 두 셰이더를 컴파일하고 하나의 프로그램으로 연결한 뒤 그 번호를 반환
GLuint createShaderProgram(const char* vertexSource, const char* fragmentSource)
{
    // 정점 셰이더 = 하나의 좌표 position 을 받아 gl_position 에 기록
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    glCompileShader(vertexShader);

    // 프레그먼드 셰이더 = 도형이 덮는 부분에 출력할 색을 정함
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
    glCompileShader(fragmentShader);

    GLuint program = glCreateProgram();
    // 셰이더를 하나씩 붙이고
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    // 붙여 둔 셰이더를 함께 사용할 수 있도록 링크
    glLinkProgram(program);

    // 즉시 삭제되지 않음
    // glDeleteProgram() 으로 프로그램을 정리하면 셰이더 분리되고,
    // 다른 프로그램에 붙어 있지 않으면 실제로 삭제됨
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);

    if(linked == GL_FALSE)
    {
        char log[1024] = {};
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::cerr << "Shader program link failed:\n" << log << '\n';

        glDeleteProgram(program);
        return 0;
    }
    return program;
}

Mesh createMesh(const float* vertices, GLsizeiptr byteSize)
{
    Mesh mesh;

    // VAO, VBO 번호 한 개를 발급해서 저장
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);

    glBindVertexArray(mesh.vao);                // VAO에 읽기 설정을 기록
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);    // VBO를 현재 작업할 버퍼로 사용

    // GL_ARRAY_BUFFER 에 연결된 버퍼에 vertices 의 좌표를 복사
    glBufferData(
        GL_ARRAY_BUFFER,
        byteSize,
        vertices,
        GL_STATIC_DRAW  // STATIC: 좌표를 거의 바꾸지 않음, DRAW: 좌표를 읽어서 그리기에 사용
    );

    // vao 0번 칸에 vbo 연결
    glVertexAttribPointer(
        0,                          // 셰이더 location = 0에 연결
        3,                          // 꼭짓점 하나에서 값 3개를 읽음
        GL_FLOAT,                   // 각 값의 타입은 float
        GL_FALSE,                   // 정규화 변환 없이 사용
        3 * sizeof(float),          // 다음 꼭짓점의 시작 위치까지 12바이트
        nullptr                     // VBO의 맨 처음(0바이트)부터 시작
    );
    glEnableVertexAttribArray(0);   // vao 의 0번 입력을 켬
    glBindVertexArray(0);           // vao 선택 해제, 기록한 설정은 유지

    return mesh;
}

int main()
{
    GLFWwindow* window = initializeWindow(800, 600, "OpenGL Journey!");

    const char* vertexSource = R"(
        #version 330 core // GLSL 3.30 Core 문법 사용

        // location = 0 -> 입력 슬롯 번호
        // in ~ -> 셰이더로 들어오는 값
        layout(location = 0) in vec3 position;
        void main()
        {
            // 네 번째 값은 w 이고, 1.0으로 고정
            // gl_position은 OpenGL이 정점의 위치를 받아 가는 내장 출력
            gl_Position = vec4(position, 1.0);
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        // color라는 이름으로 출력하겠다
        // 여기서 설정한 색으로 출력됨
        out vec4 color;
        void main()
        {
            color = vec4(1.0, 0.0, 0.0, 1.0);
        }
    )";

    // OpenGL이 만든 셰이더 프로그램
    GLuint program = createShaderProgram(vertexSource, fragmentSource);
    // 0이면 실패
    if(program == 0)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    const float vertices[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f
    };
    
    Mesh mesh = createMesh(vertices, sizeof(vertices));

    while (!glfwWindowShouldClose(window))
    {
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        
        renderTarget(program, mesh.vao, width, height);

        glfwSwapBuffers(window);
        glfwWaitEvents();
    }

    glBindVertexArray(0);
    glUseProgram(0);

    glDeleteVertexArrays(1, &mesh.vao);
    glDeleteBuffers(1, &mesh.vbo);
    glDeleteProgram(program);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

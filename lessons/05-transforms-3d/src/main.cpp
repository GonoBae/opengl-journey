#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <exception>
#include <stdexcept>

#include "Window.h"
#include "ShaderProgram.h"
#include "Mesh.h"
#include "Renderer.h"

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    int exitCode = 0;
    try // 여기서 ~Window() 호출되어 창을 정리
    {
        Window window(800, 800, "04 Renderer Structure");

        if (!gladLoadGL(glfwGetProcAddress))
        {
            throw std::runtime_error("Failed to initialize GLAD");
        }

        const char *vertexSource = R"(
            #version 330 core // GLSL 3.30 Core 문법 사용

            // location = 0 -> 입력 슬롯 번호
            // in ~ -> 셰이더로 들어오는 값
            layout(location = 0) in vec3 position;
            uniform mat4 model;
            void main()
            {
                // 네 번째 값은 w 이고, 1.0으로 고정
                // gl_position은 OpenGL이 정점의 위치를 받아 가는 내장 출력
                // gl_Position = vec4(position + offset, 1.0);

                gl_Position = model * vec4(position, 1.0);
            }
        )";

        const char *fragmentSource = R"(
            #version 330 core

            // color라는 이름으로 출력하겠다
            // 여기서 설정한 색으로 출력됨
            out vec4 color;
            void main()
            {
                color = vec4(1.0, 0.0, 0.0, 1.0);
            }
        )";
        ShaderProgram shader(vertexSource, fragmentSource);

        glm::mat4 model(1.0f);
        
        model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::translate(model, glm::vec3(0.4f, 0.0f, 0.0f));
        
        shader.SetMat4("model", model);

        const float vertices[] = {
            -.5f, -.5f, .0f,
            .5f, -.5f, .0f,
            .0f, .5f, .0f
        };

        Mesh mesh(vertices, sizeof(vertices));

        Renderer renderer;

        renderer.setClearColor(0.1f, 0.2f, 0.3f, 0.1f);
        while (!window.shouldClose())
        {
            renderer.clear();
            renderer.drawTriangle(shader, mesh);
            window.swapBuffers();
            glfwWaitEvents();
        }
    }
    catch (const std::exception &error)
    {
        // 창 생성에 실패하면 생성자에서 에러 실행
        // runtime_error가 exception 을 상속하기 때문에 catch로 받을 수 있음
        // error.what() 을 호출하면 처음에 담았던 에러 나옴
        std::cerr << error.what() << std::endl;
        exitCode = 1;
    }

    glfwTerminate();
    return exitCode;
}
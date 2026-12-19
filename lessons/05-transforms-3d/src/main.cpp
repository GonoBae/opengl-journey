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

            flat out vec3 faceColor;

            const vec3 colors[6] = vec3[6](
                vec3(1.0, 0.2, 0.2), // 앞
                vec3(0.2, 0.8, 0.3), // 뒤
                vec3(0.2, 0.5, 1.0), // 왼
                vec3(1.0, 0.5, 0.1), // 오
                vec3(1.0, 0.9, 0.2), // 위
                vec3(0.7, 0.3, 1.0) // 아래
            );

            void main()
            {
                // 네 번째 값은 w 이고, 1.0으로 고정
                // gl_position은 OpenGL이 정점의 위치를 받아 가는 내장 출력
                // gl_Position = vec4(position + offset, 1.0);

                int faceIndex = gl_VertexID / 6;
                faceColor = colors[faceIndex];
                
                gl_Position = model * vec4(position, 1.0);
            }
        )";

        const char *fragmentSource = R"(
            #version 330 core

            flat in vec3 faceColor;

            // color라는 이름으로 출력하겠다
            // 여기서 설정한 색으로 출력됨
            out vec4 color;
            void main()
            {
                color = vec4(faceColor, 1.0);
            }
        )";
        ShaderProgram shader(vertexSource, fragmentSource);

        glm::mat4 model(1.0f);
        model = glm::rotate(model, glm::radians(25.0f), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(35.0f), glm::vec3(0, 1, 0));
        shader.SetMat4("model", model);

        constexpr float h = 0.5f;
        const float vertices[] = {
            // 앞면 (+Z)
            -h, -h, h, h, -h, h, h, h, h,
            -h, -h, h, h, h, h, -h, h, h,

            // 뒷면 (-Z)
            h, -h, -h, -h, -h, -h, -h, h, -h,
            h, -h, -h, -h, h, -h, h, h, -h,

            // 왼쪽 (-X)
            -h, -h, -h, -h, -h, h, -h, h, h,
            -h, -h, -h, -h, h, h, -h, h, -h,

            // 오른쪽 (+X)
            h, -h, h, h, -h, -h, h, h, -h,
            h, -h, h, h, h, -h, h, h, h,

            // 윗면 (+Y)
            -h, h, h, h, h, h, h, h, -h,
            -h, h, h, h, h, -h, -h, h, -h,

            // 아랫면 (-Y)
            -h, -h, -h, h, -h, -h, h, -h, h,
            -h, -h, -h, h, -h, h, -h, -h, h
        };

        Mesh mesh(vertices, sizeof(vertices));

        Renderer renderer;

        renderer.setClearColor(0.1f, 0.2f, 0.3f, 0.1f);

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glEnable(GL_CULL_FACE);
        while (!window.shouldClose())
        {
            renderer.clear();
            renderer.drawMesh(shader, mesh);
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
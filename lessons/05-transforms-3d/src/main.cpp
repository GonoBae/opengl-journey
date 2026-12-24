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
            // in ~ -> 셰이더로 들어오는 값, 정점마다 전달받는 데이터
            layout(location = 0) in vec3 position;

            // uniform -> 공통으로 사용하는 데이터
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;

            // out: 데이터를 내보냄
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

                // 36개의 정점을 그리므로 ID = 0 ~ 35
                int faceIndex = gl_VertexID / 6;
                faceColor = colors[faceIndex];
                
                gl_Position = projection * view * model * vec4(position, 1.0);
            }
        )";

        const char *fragmentSource = R"(
            #version 330 core

            // in: 데이터를 전달받는다.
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
        // model = glm::rotate(model, glm::radians(25.0f), glm::vec3(1, 0, 0));
        // model = glm::rotate(model, glm::radians(35.0f), glm::vec3(0, 1, 0));
        shader.SetMat4("model", model);

        const glm::vec3 cameraPosition(0.0f, 0.0f, 6.0f);
        const glm::vec3 cameraTarget(0.0f, 0.0f, 0.0f);
        const glm::vec3 cameraUp(0.0f, 1.0f, 0.0f);

        const glm::mat4 view = glm::lookAt(
            cameraPosition,
            cameraTarget,
            cameraUp
        );

        shader.SetMat4("view", view);

        // const glm::mat4 projection = glm::perspective(
        //     glm::radians(45.0f),        // 수직 시야각(FOV)
        //     800.0f / 800.0f,            // 화면 가로세로 비율
        //     0.1f,                       // 가까운 클리핑 평면까지의 거리
        //     100.0f                      // 먼 클리핑 평면까지의 거리
        // );

        // const glm::mat4 projection = glm::ortho(
        //     -2.0f,  // Left
        //     2.0f,   // Right
        //     -2.0f,  // Bottom
        //     2.0f,   // Top
        //     0.1f,   // Near
        //     100.0f  // Far
        // );

        // shader.SetMat4("projection", projection);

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
        // 뒷면 제거
        glEnable(GL_CULL_FACE);
        glEnable(GL_DEPTH_TEST);

        glFrontFace(GL_CCW);    // 반시계 방향을 앞면으로 지정
        glCullFace(GL_BACK);    // 뒷면 제거
        while (!window.shouldClose())
        {
            int width = 0, height = 0;
            window.getFramebufferSize(width, height);

            if(width == 0 || height == 0)
            {
                glfwWaitEvents();
                continue;
            }

            glViewport(0, 0, width, height);

            const float aspect = static_cast<float>(width) / height;
            const float halfWidth = 2.0f * aspect;

            const glm::mat4 projection = glm::ortho(
                -halfWidth, halfWidth,
                -2.f, 2.f,
                -.1f, 100.f
            );
            
            shader.SetMat4("projection", projection);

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
#include "ShaderProgram.h"

#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <string>

ShaderProgram::ShaderProgram(const char *vertexSource, const char *fragmentSource)
{
    program = glCreateProgram();
    if(program == 0)
    {
        throw std::runtime_error("Failed to create shader program");
    }

    // VERTEX SHADER
    // 정점 셰이더 객체를 만들고 번호 반환
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    // 생성한 셰이더에 GLSL 소스코드를 복사
    // 1은 소스 문자열 한개, 문자열의 주소를 받으므로 &vertexSource, nullptr은 문자열 끝('\n')까지 읽으라는 의미
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    // 복사된 코드 컴파일
    glCompileShader(vertexShader);

    GLint compiled = GL_FALSE;
    // vertexShader의 컴파일 결과를 compiled에 써줘
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &compiled);
    if(compiled == GL_FALSE)
    {
        char log[1024] = {};
        glGetShaderInfoLog(vertexShader, sizeof(log), nullptr, log);

        // throw하면 객체 생성이 중단돼서 소멸자 호출이 안되기 때문
        glDeleteShader(vertexShader);
        glDeleteProgram(program);

        throw std::runtime_error(std::string("Vertex shader compilation failed:\n") + log);
    }

    // FRAGMENT SHADER
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
    glCompileShader(fragmentShader);
    
    compiled = GL_FALSE;
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &compiled);
    if(compiled == GL_FALSE)
    {
        char log[1024] = {};
        glGetShaderInfoLog(fragmentShader, sizeof(log), nullptr, log);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(program);

        throw std::runtime_error(std::string("Fragment shader compilation failed\n") + log);
    }

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program); // 붙어 있는 두 셰이더를 하나의 프로그램으로 연결

    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);

    // 삭제 예약
    // 셰이더가 지역변수라 여기서 예약을 해줘야 함
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if(linked == GL_FALSE)
    {
        char log[1024] = {};
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);

        glDeleteProgram(program);
        throw std::runtime_error(std::string("Shader program link failed\n") + log);
    }
}

ShaderProgram::~ShaderProgram()
{
    glDeleteProgram(program);
}

void ShaderProgram::use() const
{
    glUseProgram(program);
}

void ShaderProgram::SetVec3(const char *name, float x, float y, float z) const
{
    this->use();

    GLint location = glGetUniformLocation(program, name);
    glUniform3f(location, x, y, z);
}

void ShaderProgram::SetMat4(const char *name, const glm::mat4 &matrix) const
{
    this->use();

    const GLint location = glGetUniformLocation(program, name);

    if(location == -1)
        throw std::runtime_error(std::string("Uniform not found: ") + name);
    
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

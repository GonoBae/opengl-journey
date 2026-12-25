#pragma once

#include <glad/gl.h>
#include <glm/mat4x4.hpp>

class ShaderProgram
{
public:
    ShaderProgram(const char* vertexSource, const char* fragmentSource);
    ~ShaderProgram();

    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;

    void use() const;

    void SetVec3(const char* name, float x, float y, float z) const;
    void SetMat4(const char* name, const glm::mat4& matrix) const;

private:
    GLuint program = 0;

};
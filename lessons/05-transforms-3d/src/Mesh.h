#pragma once

#include <glad/gl.h>

class Mesh
{
public:
    // 어디서부터 읽을지, 몇 바이트를 VBO에 복사할지
    Mesh(const float* vertices, GLsizeiptr byteSize);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    // 어떤 정점 데이터로 읽을지 선택
    void bind() const;

    GLsizei getVertexCount() const;
private:
    // Vertex Array Object = 셰이더가 어느 VBO에서 데이터를 어떻게 읽을지 기록
    GLuint vao = 0;
    // Vertex Buffer Object = 실제 정점 데이터
    GLuint vbo = 0;

    GLsizei vertexCount = 0;
};
#include "Mesh.h"

Mesh::Mesh(const float *vertices, GLsizeiptr byteSize)
{
    // 정점 하나 (x, y, z)
    constexpr GLsizei stride = 3 * sizeof(float);
    vertexCount = static_cast<GLsizei>(byteSize / stride);

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);             // 좌표를 읽는 방법 vao 선택
    glBindBuffer(GL_ARRAY_BUFFER, vbo); // vbo를 GL_ARRAY_BUFFER에 연결
    glBufferData(                       // vertices가 가리키는 곳에서 byteSize바이트만큼 읽어 방금 선택한 vbo에 담아
        GL_ARRAY_BUFFER,
        byteSize,
        vertices,
        GL_STATIC_DRAW
    );

    // 지금 선택한 vbo
    // 0(nullptr)부터 float 3개를 좌표 하나에 읽기
    // GL_FALSE: normalized를 끄는 값
    // 0: 이 좌표를 정점 셰이더의 몇 번 입력으로 보낼지
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
    glEnableVertexAttribArray(0);

    // 현재 vao 선택을 해제
    glBindVertexArray(0);
}

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
}

void Mesh::bind() const
{
    // 다시 vao를 선택
    glBindVertexArray(vao);
}

GLsizei Mesh::getVertexCount() const
{
    return vertexCount;
}

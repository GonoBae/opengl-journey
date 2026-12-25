#include "Mesh.h"

Mesh::Mesh(const float *vertices, GLsizeiptr byteSize)
{
    // 정점 하나 (x, y, z)
    constexpr GLsizei stride = 3 * sizeof(float);
    // 4 * n 개인데 정점 하나 당 크기로 나누면 정점의 갯수 나옴
    vertexCount = static_cast<GLsizei>(byteSize / stride);

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);             // 좌표를 읽는 방법 vao 선택
    // vbo를 GL_ARRAY_BUFFER에 연결
    // GL_ARRAY_BUFFER 의 현재 작업 대상으로 vbo를 지정
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    
    // vertices가 가리키는 곳에서 byteSize바이트만큼 읽어 방금 선택한 vbo에 담아
    // 지정된 vbo에 작업
    glBufferData(
        GL_ARRAY_BUFFER,
        byteSize,
        vertices,
        GL_STATIC_DRAW
    );

    // 지금 선택한 vbo
    // 0(nullptr)부터 float 3개를 좌표 하나에 읽기
    // GL_FALSE: normalized를 끄는 값
    // 0: 이 좌표를 정점 셰이더의 몇 번 입력으로 보낼지
    // VBO의 처음부터 float 3개씩 읽고, 12바이트 간격으로 다음 정점을 찾아서 셰이더의 0번 입력 슬롯에 전달해
    glVertexAttribPointer(
        0,              // 속성 위치    layout(location=0)의 0과 연결됨, 0번 입력 슬롯인 position으로 전달
        3,              // 데이터 개수
        GL_FLOAT,       // 데이터 타입
        GL_FALSE,       // 정규화 여부
        stride,         // 정점 간격    현재 정점의 시작 위치에서 다음 정점의 시작 위치까지 몇 바이트 이동할지 (현재 12바이트)
        nullptr         // 시작 위치    0 바이트 위치부터 읽어라
    );
    // 활성화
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

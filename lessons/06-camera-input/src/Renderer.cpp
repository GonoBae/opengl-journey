#include "Renderer.h"
#include "ShaderProgram.h"
#include "Mesh.h"

#include <glad/gl.h>

void Renderer::clear() const
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::drawMesh(const ShaderProgram &shader, const Mesh &mesh) const
{
    shader.use();
    // 이번에 그릴 때 이 메시의 정점 데이터를 써
    mesh.bind();
    // 0부터 3개의 데이터를 읽어서 삼각형 그려
    // GPU에 그리기 명령을 내림 -> GPU가 처리하면서 셰이더가 실행
    glDrawArrays(GL_TRIANGLES, 0, mesh.getVertexCount());
}

void Renderer::setClearColor(float red, float green, float blue, float alpha) const
{
    glClearColor(red, green, blue, alpha);
}
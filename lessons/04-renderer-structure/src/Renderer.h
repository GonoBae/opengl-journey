#pragma once

class ShaderProgram;
class Mesh;

class Renderer
{
public:

    void drawTriangle(const ShaderProgram& shader, const Mesh& mesh) const;
private:
    
};
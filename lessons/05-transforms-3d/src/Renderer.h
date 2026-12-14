#pragma once

class ShaderProgram;
class Mesh;

class Renderer
{
public:
    void setClearColor(float red, float green, float blue, float alpha) const;
    void clear() const;
    void drawTriangle(const ShaderProgram& shader, const Mesh& mesh) const;
    
private:
    
};
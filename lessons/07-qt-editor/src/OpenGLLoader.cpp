#include "OpenGLLoader.h"
#include <glad/gl.h>

bool loadOpenGL(GLProcLoader getProcAddress)
{
    return gladLoadGL(getProcAddress) != 0 && GLAD_GL_VERSION_3_3;
}

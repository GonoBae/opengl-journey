#include "Viewport.h"
#include <OpenGL/gl.h>


Viewport::Viewport(QWidget* parent)
    : QOpenGLWidget(parent)
{
}

void Viewport::initializeGL() {
    initializeOpenGLFunctions();   
}

void Viewport::paintGL() {
    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

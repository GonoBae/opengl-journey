#include "Viewport.h"
#include "OpenGLLoader.h"

#include <QOpenGLContext>
#include <QDebug>


Viewport::Viewport(QWidget* parent)
    : QOpenGLWidget(parent)
{
}

void Viewport::initializeGL() {
    initializeOpenGLFunctions();

    // 람다 생성, 동작 X
    auto getProcAddress = [](const char* name)
    {
        return QOpenGLContext::currentContext()->getProcAddress(name);
    };

    // 람다 함수 포인터 전달
    if(!loadOpenGL(getProcAddress))
    {
        qWarning() << "GLAD failed: OpenGL 3.3 required";
        return;
    }

    qInfo() << "GLAD ready" << context()->format().version();
}

void Viewport::paintGL() {
    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

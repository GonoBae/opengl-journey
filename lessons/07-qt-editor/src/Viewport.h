#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>

class Viewport : public QOpenGLWidget, protected QOpenGLFunctions
{
public:
    explicit Viewport(QWidget* parent = nullptr);

protected:
    void initializeGL() override;
    void paintGL() override;
};
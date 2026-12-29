#include <QApplication>
#include <QMainWindow>

#include <QDockWidget>
#include <QLabel>
#include <QListWidget>

#include <QSurfaceFormat>
#include "Viewport.h"

int main(int argc, char* argv[])
{
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);

    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);
    
    QMainWindow window;
    window.setWindowTitle("OpenGL Journey Editor");
    window.resize(1280, 800);

    auto* viewport = new Viewport(&window);

    window.setCentralWidget(viewport);

    auto* outliner = new QDockWidget("Outliner", &window);

    auto* objectList = new QListWidget(outliner);
    objectList->addItem("Cube");

    outliner->setWidget(objectList);

    window.addDockWidget(Qt::LeftDockWidgetArea, outliner);

    auto* details = new QDockWidget("Details", &window);

    details->setWidget(new QLabel("Transform", details));
    details->setMinimumWidth(220);

    window.addDockWidget(Qt::RightDockWidgetArea, details);

    window.show();
    
    return app.exec();
}
find_package(Qt6 REQUIRED COMPONENTS 
    Widgets
    OpenGLWidgets
)

qt_standard_project_setup()

qt_add_executable(opengl_journey
    src/main.cpp
    src/Viewport.cpp
)

target_link_libraries(opengl_journey PRIVATE
    Qt6::Widgets
    Qt6::OpenGLWidgets
)
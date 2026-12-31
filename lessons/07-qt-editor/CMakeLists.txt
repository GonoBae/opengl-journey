include(FetchContent)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glm)

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    OpenGLWidgets
)

qt_standard_project_setup()

qt_add_executable(opengl_journey
    src/main.cpp
    src/Viewport.cpp
    src/OpenGLLoader.cpp
)

target_link_libraries(opengl_journey PRIVATE
    Qt6::Widgets
    Qt6::OpenGLWidgets
    glm::glm
    glad
)

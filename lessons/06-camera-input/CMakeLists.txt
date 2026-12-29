# 이 파일은 루트 CMakeLists.txt에서 선택한 경우에만 포함됩니다.
include(FetchContent)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glm)

add_executable(opengl_journey
    src/main.cpp
    src/Window.cpp
    src/ShaderProgram.cpp
    src/Mesh.cpp
    src/Renderer.cpp
    src/Camera.cpp
)
target_link_libraries(opengl_journey
    PRIVATE
    glfw 
    glad
    glm::glm
    OpenGL::GL
)
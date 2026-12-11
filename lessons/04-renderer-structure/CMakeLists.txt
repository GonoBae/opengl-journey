# 이 파일은 루트 CMakeLists.txt에서 선택한 경우에만 포함됩니다.
add_executable(opengl_journey
    src/main.cpp
    src/Window.cpp
    src/ShaderProgram.cpp
    src/Mesh.cpp
    src/Renderer.cpp
)
target_link_libraries(opengl_journey
    PRIVATE
    glfw 
    glad
    OpenGL::GL
)
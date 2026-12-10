# 이 파일은 루트 CMakeLists.txt에서 선택한 경우에만 포함됩니다.
add_executable(opengl_journey
    src/main.cpp
    src/Window.cpp
)
target_link_libraries(opengl_journey
    PRIVATE
    glfw 
    glad
    OpenGL::GL
)
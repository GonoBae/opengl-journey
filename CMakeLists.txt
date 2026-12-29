cmake_minimum_required(VERSION 3.20)

project(OpenGLJourney LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 한 번에 하나의 학습 단계를 선택합니다.
# Lesson 이라는 설정을 만들고, 기본값을 02-color-buffers로 지정
set(LESSON "02-color-buffers" CACHE STRING "Lesson to build")
set(AVAILABLE_LESSONS
    "00-setup"
    "01-window-context"
    "02-color-buffers"
    "03-triangle-shaders"
    "04-renderer-structure"
    "05-transforms-3d"
    "06-camera-input"
    "07-qt-editor"
)
set_property(               # 설정해라
    CACHE LESSON            # 캐시 변수 LESSON
    PROPERTY STRINGS        # "문자열 선택 후보" 속성을
    ${AVAILABLE_LESSONS}    # 이 목록으로
)

if(NOT LESSON IN_LIST AVAILABLE_LESSONS)
    message(FATAL_ERROR
        "Unknown or unimplemented LESSON '${LESSON}'. Available: ${AVAILABLE_LESSONS}"
    )
endif()

# 소스가 하위 폴더에 있어도 기존 실행 파일 위치를 유지합니다.
# Visual Studio: build/Debug/opengl_journey.exe
# Makefiles: build-macos/opengl_journey
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# Hello World 단계에는 GLFW/OpenGL이 필요하지 않습니다.
if(NOT LESSON STREQUAL "00-setup" AND NOT LESSON STREQUAL "07-qt-editor")
    include(FetchContent)

    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glfw)

    # GLFW 소스도 UTF-8로 읽어 한국어 Windows의 C4819를 방지합니다.
    if(MSVC)
        target_compile_options(glfw PRIVATE /utf-8)
    endif()

    find_package(OpenGL REQUIRED)
endif()

# 기본 빌드에 무조건 포함하지 않음. glad에 연결되어 있으면 빌드에 포함
add_subdirectory(external/glad EXCLUDE_FROM_ALL)
# 지정한 폴더의 CMakeLists.txt도 읽고 그 안의 지시를 처리해라
add_subdirectory("lessons/${LESSON}")

if(MSVC)
    target_compile_options(opengl_journey PRIVATE /utf-8)
endif()

message(STATUS "OpenGL Journey lesson: ${LESSON}")

# 명령어
# CMAKE -S . -B build/windows/02-color-buffers -G "Visual Studio 17 2022" -A x64 -DLESSON=02-color-buffers
# -DLESSON= <= 캐시 변수 값을 지정하는 옵션
add_library(glad STATIC src/gl.c)

# 헤더를 찾을 경로 지원
target_include_directories(glad PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
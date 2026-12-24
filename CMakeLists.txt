cmake_minimum_required(VERSION 3.16)

project(LearnOpenGL LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main
    src/main.cpp
    src/glad.c
)

target_include_directories(main PRIVATE include)

target_link_libraries(main PRIVATE
    "${CMAKE_SOURCE_DIR}/lib/libglfw3.a"
    "-framework Cocoa"
    "-framework OpenGL"
    "-framework IOKit"
    "-framework QuartzCore"
)
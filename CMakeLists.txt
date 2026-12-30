cmake_minimum_required(VERSION 3.10)
project(BounceBalls CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(bounce-balls
    src/main.cpp
    src/gl_canvas2d.cpp
    src/bmp.cpp
)
target_link_libraries(bounce-balls PRIVATE GLUT::GLUT OpenGL::GL OpenGL::GLU)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 3.10)
project(MyOpengl)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(assimp REQUIRED)

include_directories(. include/)


set(SOURCES
    main.cpp
    Shader.cpp
    input.cpp
    stb_image.cpp
    src/gl.c
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME}
    PUBLIC
    OpenGL::GL
    glfw
    assimp::assimp
    ${CMAKE_DL_LIBS}
    pthread
)

cmake_minimum_required(VERSION 3.16)
project(3D_Rendering)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libgcc -static-libstdc++")

set(CMAKE_CXX_STANDARD 23)

add_executable(app src/main.cpp)

add_subdirectory(extern/bgfx.cmake)
add_subdirectory(extern/glfw)

target_link_libraries(app
    PRIVATE bgfx bimg bx glfw)

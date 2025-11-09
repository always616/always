cmake_minimum_required(VERSION 3.16)
project(GalgameDemo)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_ttf REQUIRED)


add_executable(galgame_demo
    src/main.cpp
    src/Game.cpp
    src/Game.h
)

target_link_libraries(galgame_demo
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_ttf::SDL3_ttf
)

# 复制资源文件
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
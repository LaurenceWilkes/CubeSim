cmake_minimum_required(VERSION 3.24)

project(CubeSim LANGUAGES C CXX)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.0
    GIT_SHALLOW TRUE
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

add_executable(cube
    src/main.cpp
    src/renderer.cpp
    src/cube.cpp
    src/collision.cpp
    src/wall.cpp
)

target_compile_features(cube PRIVATE cxx_std_17)

target_link_libraries(cube PRIVATE raylib)

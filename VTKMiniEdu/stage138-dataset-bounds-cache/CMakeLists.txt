cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage138 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage138_tests
  Tests/test_stage138.cpp
)
target_include_directories(stage138_tests PRIVATE MiniVTK)
target_link_libraries(stage138_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage138_tests COMMAND stage138_tests)

add_executable(stage138_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage138_demo PRIVATE MiniVTK)
target_link_libraries(stage138_demo PRIVATE opengl32 glu32 gdi32)

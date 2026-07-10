cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage12 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage12_tests
  Tests/test_stage12.cpp
)
target_include_directories(stage12_tests PRIVATE MiniVTK)
add_test(NAME stage12_tests COMMAND stage12_tests)

add_executable(stage12_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage12_demo PRIVATE MiniVTK)
target_link_libraries(stage12_demo PRIVATE opengl32 glu32 gdi32)

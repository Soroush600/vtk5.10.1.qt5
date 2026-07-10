cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage10 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage10_tests
  Tests/test_stage10.cpp
)
target_include_directories(stage10_tests PRIVATE MiniVTK)
add_test(NAME stage10_tests COMMAND stage10_tests)

add_executable(stage10_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage10_demo PRIVATE MiniVTK)
target_link_libraries(stage10_demo PRIVATE opengl32 glu32 gdi32)

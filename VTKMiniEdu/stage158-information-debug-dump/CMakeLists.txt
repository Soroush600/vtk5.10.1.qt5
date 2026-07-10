cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage158 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage158_tests
  Tests/test_stage158.cpp
)
target_include_directories(stage158_tests PRIVATE MiniVTK)
target_link_libraries(stage158_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage158_tests COMMAND stage158_tests)

add_executable(stage158_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage158_demo PRIVATE MiniVTK)
target_link_libraries(stage158_demo PRIVATE opengl32 glu32 gdi32)

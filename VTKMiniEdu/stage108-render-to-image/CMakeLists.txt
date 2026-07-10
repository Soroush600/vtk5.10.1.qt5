cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage108 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage108_tests
  Tests/test_stage108.cpp
)
target_include_directories(stage108_tests PRIVATE MiniVTK)
target_link_libraries(stage108_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage108_tests COMMAND stage108_tests)

add_executable(stage108_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage108_demo PRIVATE MiniVTK)
target_link_libraries(stage108_demo PRIVATE opengl32 glu32 gdi32)

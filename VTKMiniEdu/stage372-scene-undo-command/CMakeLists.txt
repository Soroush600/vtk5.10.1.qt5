cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage372 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage372_tests
  Tests/test_stage372.cpp
)
target_include_directories(stage372_tests PRIVATE MiniVTK)
target_link_libraries(stage372_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage372_tests COMMAND stage372_tests)

add_executable(stage372_demo
  Demo/main.cpp
)
target_include_directories(stage372_demo PRIVATE MiniVTK)
target_link_libraries(stage372_demo PRIVATE opengl32 glu32 gdi32)
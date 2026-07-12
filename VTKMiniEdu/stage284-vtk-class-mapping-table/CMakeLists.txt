cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage284 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage284_tests
  Tests/test_stage284.cpp
)
target_include_directories(stage284_tests PRIVATE MiniVTK)
target_link_libraries(stage284_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage284_tests COMMAND stage284_tests)

add_executable(stage284_demo
  Demo/main.cpp
)
target_include_directories(stage284_demo PRIVATE MiniVTK)
target_link_libraries(stage284_demo PRIVATE opengl32 glu32 gdi32)
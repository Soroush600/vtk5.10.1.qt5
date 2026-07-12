cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage330 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage330_tests
  Tests/test_stage330.cpp
)
target_include_directories(stage330_tests PRIVATE MiniVTK)
target_link_libraries(stage330_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage330_tests COMMAND stage330_tests)

add_executable(stage330_demo
  Demo/main.cpp
)
target_include_directories(stage330_demo PRIVATE MiniVTK)
target_link_libraries(stage330_demo PRIVATE opengl32 glu32 gdi32)
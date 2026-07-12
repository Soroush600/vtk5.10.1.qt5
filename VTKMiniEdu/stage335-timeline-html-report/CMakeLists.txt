cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage335 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage335_tests
  Tests/test_stage335.cpp
)
target_include_directories(stage335_tests PRIVATE MiniVTK)
target_link_libraries(stage335_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage335_tests COMMAND stage335_tests)

add_executable(stage335_demo
  Demo/main.cpp
)
target_include_directories(stage335_demo PRIVATE MiniVTK)
target_link_libraries(stage335_demo PRIVATE opengl32 glu32 gdi32)
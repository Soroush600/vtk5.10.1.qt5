cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage293 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage293_tests
  Tests/test_stage293.cpp
)
target_include_directories(stage293_tests PRIVATE MiniVTK)
target_link_libraries(stage293_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage293_tests COMMAND stage293_tests)

add_executable(stage293_demo
  Demo/main.cpp
)
target_include_directories(stage293_demo PRIVATE MiniVTK)
target_link_libraries(stage293_demo PRIVATE opengl32 glu32 gdi32)
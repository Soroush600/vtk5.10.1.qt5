cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage320 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage320_tests
  Tests/test_stage320.cpp
)
target_include_directories(stage320_tests PRIVATE MiniVTK)
target_link_libraries(stage320_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage320_tests COMMAND stage320_tests)

add_executable(stage320_demo
  Demo/main.cpp
)
target_include_directories(stage320_demo PRIVATE MiniVTK)
target_link_libraries(stage320_demo PRIVATE opengl32 glu32 gdi32)
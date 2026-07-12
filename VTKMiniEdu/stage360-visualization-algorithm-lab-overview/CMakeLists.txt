cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage360 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage360_tests
  Tests/test_stage360.cpp
)
target_include_directories(stage360_tests PRIVATE MiniVTK)
target_link_libraries(stage360_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage360_tests COMMAND stage360_tests)

add_executable(stage360_demo
  Demo/main.cpp
)
target_include_directories(stage360_demo PRIVATE MiniVTK)
target_link_libraries(stage360_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage359 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage359_tests
  Tests/test_stage359.cpp
)
target_include_directories(stage359_tests PRIVATE MiniVTK)
target_link_libraries(stage359_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage359_tests COMMAND stage359_tests)

add_executable(stage359_demo
  Demo/main.cpp
)
target_include_directories(stage359_demo PRIVATE MiniVTK)
target_link_libraries(stage359_demo PRIVATE opengl32 glu32 gdi32)
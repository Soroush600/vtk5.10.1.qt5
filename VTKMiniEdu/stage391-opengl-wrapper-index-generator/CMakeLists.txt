cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage391 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage391_tests
  Tests/test_stage391.cpp
)
target_include_directories(stage391_tests PRIVATE MiniVTK)
target_link_libraries(stage391_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage391_tests COMMAND stage391_tests)

add_executable(stage391_demo
  Demo/main.cpp
)
target_include_directories(stage391_demo PRIVATE MiniVTK)
target_link_libraries(stage391_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage204 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage204_tests
  Tests/test_stage204.cpp
)
target_include_directories(stage204_tests PRIVATE MiniVTK)
target_link_libraries(stage204_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage204_tests COMMAND stage204_tests)

add_executable(stage204_demo
  Demo/main.cpp
)
target_include_directories(stage204_demo PRIVATE MiniVTK)
target_link_libraries(stage204_demo PRIVATE opengl32 glu32 gdi32)


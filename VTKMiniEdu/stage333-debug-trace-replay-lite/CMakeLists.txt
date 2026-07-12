cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage333 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage333_tests
  Tests/test_stage333.cpp
)
target_include_directories(stage333_tests PRIVATE MiniVTK)
target_link_libraries(stage333_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage333_tests COMMAND stage333_tests)

add_executable(stage333_demo
  Demo/main.cpp
)
target_include_directories(stage333_demo PRIVATE MiniVTK)
target_link_libraries(stage333_demo PRIVATE opengl32 glu32 gdi32)
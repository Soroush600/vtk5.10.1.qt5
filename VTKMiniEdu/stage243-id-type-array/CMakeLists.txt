cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage243 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage243_tests
  Tests/test_stage243.cpp
)
target_include_directories(stage243_tests PRIVATE MiniVTK)
target_link_libraries(stage243_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage243_tests COMMAND stage243_tests)

add_executable(stage243_demo
  Demo/main.cpp
)
target_include_directories(stage243_demo PRIVATE MiniVTK)
target_link_libraries(stage243_demo PRIVATE opengl32 glu32 gdi32)
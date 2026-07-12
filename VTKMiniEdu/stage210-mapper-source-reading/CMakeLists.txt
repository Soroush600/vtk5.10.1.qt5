cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage210 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage210_tests
  Tests/test_stage210.cpp
)
target_include_directories(stage210_tests PRIVATE MiniVTK)
target_link_libraries(stage210_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage210_tests COMMAND stage210_tests)

add_executable(stage210_demo
  Demo/main.cpp
)
target_include_directories(stage210_demo PRIVATE MiniVTK)
target_link_libraries(stage210_demo PRIVATE opengl32 glu32 gdi32)


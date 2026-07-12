cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage345 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage345_tests
  Tests/test_stage345.cpp
)
target_include_directories(stage345_tests PRIVATE MiniVTK)
target_link_libraries(stage345_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage345_tests COMMAND stage345_tests)

add_executable(stage345_demo
  Demo/main.cpp
)
target_include_directories(stage345_demo PRIVATE MiniVTK)
target_link_libraries(stage345_demo PRIVATE opengl32 glu32 gdi32)
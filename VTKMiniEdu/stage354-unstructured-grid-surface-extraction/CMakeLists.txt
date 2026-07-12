cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage354 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage354_tests
  Tests/test_stage354.cpp
)
target_include_directories(stage354_tests PRIVATE MiniVTK)
target_link_libraries(stage354_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage354_tests COMMAND stage354_tests)

add_executable(stage354_demo
  Demo/main.cpp
)
target_include_directories(stage354_demo PRIVATE MiniVTK)
target_link_libraries(stage354_demo PRIVATE opengl32 glu32 gdi32)
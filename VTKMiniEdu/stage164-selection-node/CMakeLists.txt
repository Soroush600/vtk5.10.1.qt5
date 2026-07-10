cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage164 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage164_tests
  Tests/test_stage164.cpp
)
target_include_directories(stage164_tests PRIVATE MiniVTK)
target_link_libraries(stage164_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage164_tests COMMAND stage164_tests)

add_executable(stage164_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage164_demo PRIVATE MiniVTK)
target_link_libraries(stage164_demo PRIVATE opengl32 glu32 gdi32)

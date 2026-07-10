cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage75 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage75_tests
  Tests/test_stage75.cpp
)
target_include_directories(stage75_tests PRIVATE MiniVTK)
target_link_libraries(stage75_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage75_tests COMMAND stage75_tests)

add_executable(stage75_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage75_demo PRIVATE MiniVTK)
target_link_libraries(stage75_demo PRIVATE opengl32 glu32 gdi32)

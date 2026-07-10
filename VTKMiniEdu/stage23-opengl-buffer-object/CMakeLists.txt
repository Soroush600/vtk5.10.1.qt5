cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage23 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage23_tests
  Tests/test_stage23.cpp
)
target_include_directories(stage23_tests PRIVATE MiniVTK)
target_link_libraries(stage23_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage23_tests COMMAND stage23_tests)

add_executable(stage23_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage23_demo PRIVATE MiniVTK)
target_link_libraries(stage23_demo PRIVATE opengl32 glu32 gdi32)

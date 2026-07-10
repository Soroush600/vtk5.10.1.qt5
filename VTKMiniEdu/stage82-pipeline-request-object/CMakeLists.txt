cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage82 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage82_tests
  Tests/test_stage82.cpp
)
target_include_directories(stage82_tests PRIVATE MiniVTK)
target_link_libraries(stage82_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage82_tests COMMAND stage82_tests)

add_executable(stage82_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage82_demo PRIVATE MiniVTK)
target_link_libraries(stage82_demo PRIVATE opengl32 glu32 gdi32)

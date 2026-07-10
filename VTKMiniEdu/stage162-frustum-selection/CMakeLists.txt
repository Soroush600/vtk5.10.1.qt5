cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage162 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage162_tests
  Tests/test_stage162.cpp
)
target_include_directories(stage162_tests PRIVATE MiniVTK)
target_link_libraries(stage162_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage162_tests COMMAND stage162_tests)

add_executable(stage162_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage162_demo PRIVATE MiniVTK)
target_link_libraries(stage162_demo PRIVATE opengl32 glu32 gdi32)

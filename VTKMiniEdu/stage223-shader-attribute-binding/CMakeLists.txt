cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage223 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage223_tests
  Tests/test_stage223.cpp
)
target_include_directories(stage223_tests PRIVATE MiniVTK)
target_link_libraries(stage223_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage223_tests COMMAND stage223_tests)

add_executable(stage223_demo
  Demo/main.cpp
)
target_include_directories(stage223_demo PRIVATE MiniVTK)
target_link_libraries(stage223_demo PRIVATE opengl32 glu32 gdi32)
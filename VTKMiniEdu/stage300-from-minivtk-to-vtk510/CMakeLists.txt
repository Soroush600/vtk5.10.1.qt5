cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage300 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage300_tests
  Tests/test_stage300.cpp
)
target_include_directories(stage300_tests PRIVATE MiniVTK)
target_link_libraries(stage300_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage300_tests COMMAND stage300_tests)

add_executable(stage300_demo
  Demo/main.cpp
)
target_include_directories(stage300_demo PRIVATE MiniVTK)
target_link_libraries(stage300_demo PRIVATE opengl32 glu32 gdi32)
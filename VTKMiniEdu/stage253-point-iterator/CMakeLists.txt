cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage253 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage253_tests
  Tests/test_stage253.cpp
)
target_include_directories(stage253_tests PRIVATE MiniVTK)
target_link_libraries(stage253_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage253_tests COMMAND stage253_tests)

add_executable(stage253_demo
  Demo/main.cpp
)
target_include_directories(stage253_demo PRIVATE MiniVTK)
target_link_libraries(stage253_demo PRIVATE opengl32 glu32 gdi32)
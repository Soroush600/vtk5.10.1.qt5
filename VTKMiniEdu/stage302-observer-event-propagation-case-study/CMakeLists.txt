cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage302 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage302_tests
  Tests/test_stage302.cpp
)
target_include_directories(stage302_tests PRIVATE MiniVTK)
target_link_libraries(stage302_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage302_tests COMMAND stage302_tests)

add_executable(stage302_demo
  Demo/main.cpp
)
target_include_directories(stage302_demo PRIVATE MiniVTK)
target_link_libraries(stage302_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage283 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage283_tests
  Tests/test_stage283.cpp
)
target_include_directories(stage283_tests PRIVATE MiniVTK)
target_link_libraries(stage283_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage283_tests COMMAND stage283_tests)

add_executable(stage283_demo
  Demo/main.cpp
)
target_include_directories(stage283_demo PRIVATE MiniVTK)
target_link_libraries(stage283_demo PRIVATE opengl32 glu32 gdi32)
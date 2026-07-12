cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage224 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage224_tests
  Tests/test_stage224.cpp
)
target_include_directories(stage224_tests PRIVATE MiniVTK)
target_link_libraries(stage224_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage224_tests COMMAND stage224_tests)

add_executable(stage224_demo
  Demo/main.cpp
)
target_include_directories(stage224_demo PRIVATE MiniVTK)
target_link_libraries(stage224_demo PRIVATE opengl32 glu32 gdi32)
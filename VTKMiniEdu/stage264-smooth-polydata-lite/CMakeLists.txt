cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage264 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage264_tests
  Tests/test_stage264.cpp
)
target_include_directories(stage264_tests PRIVATE MiniVTK)
target_link_libraries(stage264_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage264_tests COMMAND stage264_tests)

add_executable(stage264_demo
  Demo/main.cpp
)
target_include_directories(stage264_demo PRIVATE MiniVTK)
target_link_libraries(stage264_demo PRIVATE opengl32 glu32 gdi32)
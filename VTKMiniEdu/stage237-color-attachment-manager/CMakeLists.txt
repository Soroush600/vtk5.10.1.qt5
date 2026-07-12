cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage237 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage237_tests
  Tests/test_stage237.cpp
)
target_include_directories(stage237_tests PRIVATE MiniVTK)
target_link_libraries(stage237_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage237_tests COMMAND stage237_tests)

add_executable(stage237_demo
  Demo/main.cpp
)
target_include_directories(stage237_demo PRIVATE MiniVTK)
target_link_libraries(stage237_demo PRIVATE opengl32 glu32 gdi32)
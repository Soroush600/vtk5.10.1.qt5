cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage246 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage246_tests
  Tests/test_stage246.cpp
)
target_include_directories(stage246_tests PRIVATE MiniVTK)
target_link_libraries(stage246_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage246_tests COMMAND stage246_tests)

add_executable(stage246_demo
  Demo/main.cpp
)
target_include_directories(stage246_demo PRIVATE MiniVTK)
target_link_libraries(stage246_demo PRIVATE opengl32 glu32 gdi32)
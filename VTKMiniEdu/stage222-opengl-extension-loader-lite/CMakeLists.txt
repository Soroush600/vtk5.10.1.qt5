cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage222 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage222_tests
  Tests/test_stage222.cpp
)
target_include_directories(stage222_tests PRIVATE MiniVTK)
target_link_libraries(stage222_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage222_tests COMMAND stage222_tests)

add_executable(stage222_demo
  Demo/main.cpp
)
target_include_directories(stage222_demo PRIVATE MiniVTK)
target_link_libraries(stage222_demo PRIVATE opengl32 glu32 gdi32)
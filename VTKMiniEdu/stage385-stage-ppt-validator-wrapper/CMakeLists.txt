cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage385 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage385_tests
  Tests/test_stage385.cpp
)
target_include_directories(stage385_tests PRIVATE MiniVTK)
target_link_libraries(stage385_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage385_tests COMMAND stage385_tests)

add_executable(stage385_demo
  Demo/main.cpp
)
target_include_directories(stage385_demo PRIVATE MiniVTK)
target_link_libraries(stage385_demo PRIVATE opengl32 glu32 gdi32)
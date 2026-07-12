cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage297 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage297_tests
  Tests/test_stage297.cpp
)
target_include_directories(stage297_tests PRIVATE MiniVTK)
target_link_libraries(stage297_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage297_tests COMMAND stage297_tests)

add_executable(stage297_demo
  Demo/main.cpp
)
target_include_directories(stage297_demo PRIVATE MiniVTK)
target_link_libraries(stage297_demo PRIVATE opengl32 glu32 gdi32)
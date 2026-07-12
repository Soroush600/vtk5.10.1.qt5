cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage207 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage207_tests
  Tests/test_stage207.cpp
)
target_include_directories(stage207_tests PRIVATE MiniVTK)
target_link_libraries(stage207_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage207_tests COMMAND stage207_tests)

add_executable(stage207_demo
  Demo/main.cpp
)
target_include_directories(stage207_demo PRIVATE MiniVTK)
target_link_libraries(stage207_demo PRIVATE opengl32 glu32 gdi32)


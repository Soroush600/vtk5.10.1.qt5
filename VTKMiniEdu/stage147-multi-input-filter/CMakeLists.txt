cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage147 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage147_tests
  Tests/test_stage147.cpp
)
target_include_directories(stage147_tests PRIVATE MiniVTK)
target_link_libraries(stage147_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage147_tests COMMAND stage147_tests)

add_executable(stage147_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage147_demo PRIVATE MiniVTK)
target_link_libraries(stage147_demo PRIVATE opengl32 glu32 gdi32)

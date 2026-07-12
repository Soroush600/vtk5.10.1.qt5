cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage400 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage400_tests
  Tests/test_stage400.cpp
)
target_include_directories(stage400_tests PRIVATE MiniVTK)
target_link_libraries(stage400_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage400_tests COMMAND stage400_tests)

add_executable(stage400_demo
  Demo/main.cpp
)
target_include_directories(stage400_demo PRIVATE MiniVTK)
target_link_libraries(stage400_demo PRIVATE opengl32 glu32 gdi32)
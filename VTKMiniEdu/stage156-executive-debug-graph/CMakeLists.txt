cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage156 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage156_tests
  Tests/test_stage156.cpp
)
target_include_directories(stage156_tests PRIVATE MiniVTK)
target_link_libraries(stage156_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage156_tests COMMAND stage156_tests)

add_executable(stage156_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage156_demo PRIVATE MiniVTK)
target_link_libraries(stage156_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage384 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage384_tests
  Tests/test_stage384.cpp
)
target_include_directories(stage384_tests PRIVATE MiniVTK)
target_link_libraries(stage384_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage384_tests COMMAND stage384_tests)

add_executable(stage384_demo
  Demo/main.cpp
)
target_include_directories(stage384_demo PRIVATE MiniVTK)
target_link_libraries(stage384_demo PRIVATE opengl32 glu32 gdi32)
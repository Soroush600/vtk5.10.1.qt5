cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage255 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage255_tests
  Tests/test_stage255.cpp
)
target_include_directories(stage255_tests PRIVATE MiniVTK)
target_link_libraries(stage255_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage255_tests COMMAND stage255_tests)

add_executable(stage255_demo
  Demo/main.cpp
)
target_include_directories(stage255_demo PRIVATE MiniVTK)
target_link_libraries(stage255_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage235 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage235_tests
  Tests/test_stage235.cpp
)
target_include_directories(stage235_tests PRIVATE MiniVTK)
target_link_libraries(stage235_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage235_tests COMMAND stage235_tests)

add_executable(stage235_demo
  Demo/main.cpp
)
target_include_directories(stage235_demo PRIVATE MiniVTK)
target_link_libraries(stage235_demo PRIVATE opengl32 glu32 gdi32)
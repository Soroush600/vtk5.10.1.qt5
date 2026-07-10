cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage195 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage195_tests
  Tests/test_stage195.cpp
)
target_include_directories(stage195_tests PRIVATE MiniVTK)
target_link_libraries(stage195_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage195_tests COMMAND stage195_tests)

add_executable(stage195_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage195_demo PRIVATE MiniVTK)
target_link_libraries(stage195_demo PRIVATE opengl32 glu32 gdi32)

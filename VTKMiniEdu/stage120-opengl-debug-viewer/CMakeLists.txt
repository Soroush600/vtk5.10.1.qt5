cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage120 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage120_tests
  Tests/test_stage120.cpp
)
target_include_directories(stage120_tests PRIVATE MiniVTK)
target_link_libraries(stage120_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage120_tests COMMAND stage120_tests)

add_executable(stage120_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage120_demo PRIVATE MiniVTK)
target_link_libraries(stage120_demo PRIVATE opengl32 glu32 gdi32)

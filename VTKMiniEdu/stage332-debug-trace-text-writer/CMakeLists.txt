cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage332 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage332_tests
  Tests/test_stage332.cpp
)
target_include_directories(stage332_tests PRIVATE MiniVTK)
target_link_libraries(stage332_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage332_tests COMMAND stage332_tests)

add_executable(stage332_demo
  Demo/main.cpp
)
target_include_directories(stage332_demo PRIVATE MiniVTK)
target_link_libraries(stage332_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage219 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage219_tests
  Tests/test_stage219.cpp
)
target_include_directories(stage219_tests PRIVATE MiniVTK)
target_link_libraries(stage219_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage219_tests COMMAND stage219_tests)

add_executable(stage219_demo
  Demo/main.cpp
)
target_include_directories(stage219_demo PRIVATE MiniVTK)
target_link_libraries(stage219_demo PRIVATE opengl32 glu32 gdi32)


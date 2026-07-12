cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage217 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage217_tests
  Tests/test_stage217.cpp
)
target_include_directories(stage217_tests PRIVATE MiniVTK)
target_link_libraries(stage217_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage217_tests COMMAND stage217_tests)

add_executable(stage217_demo
  Demo/main.cpp
)
target_include_directories(stage217_demo PRIVATE MiniVTK)
target_link_libraries(stage217_demo PRIVATE opengl32 glu32 gdi32)


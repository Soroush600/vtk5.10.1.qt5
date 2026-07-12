cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage221 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage221_tests
  Tests/test_stage221.cpp
)
target_include_directories(stage221_tests PRIVATE MiniVTK)
target_link_libraries(stage221_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage221_tests COMMAND stage221_tests)

add_executable(stage221_demo
  Demo/main.cpp
)
target_include_directories(stage221_demo PRIVATE MiniVTK)
target_link_libraries(stage221_demo PRIVATE opengl32 glu32 gdi32)
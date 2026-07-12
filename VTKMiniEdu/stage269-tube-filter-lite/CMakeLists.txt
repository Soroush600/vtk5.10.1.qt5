cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage269 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage269_tests
  Tests/test_stage269.cpp
)
target_include_directories(stage269_tests PRIVATE MiniVTK)
target_link_libraries(stage269_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage269_tests COMMAND stage269_tests)

add_executable(stage269_demo
  Demo/main.cpp
)
target_include_directories(stage269_demo PRIVATE MiniVTK)
target_link_libraries(stage269_demo PRIVATE opengl32 glu32 gdi32)
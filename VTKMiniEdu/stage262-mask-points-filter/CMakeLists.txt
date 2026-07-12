cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage262 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage262_tests
  Tests/test_stage262.cpp
)
target_include_directories(stage262_tests PRIVATE MiniVTK)
target_link_libraries(stage262_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage262_tests COMMAND stage262_tests)

add_executable(stage262_demo
  Demo/main.cpp
)
target_include_directories(stage262_demo PRIVATE MiniVTK)
target_link_libraries(stage262_demo PRIVATE opengl32 glu32 gdi32)
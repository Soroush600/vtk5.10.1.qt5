cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage261 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage261_tests
  Tests/test_stage261.cpp
)
target_include_directories(stage261_tests PRIVATE MiniVTK)
target_link_libraries(stage261_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage261_tests COMMAND stage261_tests)

add_executable(stage261_demo
  Demo/main.cpp
)
target_include_directories(stage261_demo PRIVATE MiniVTK)
target_link_libraries(stage261_demo PRIVATE opengl32 glu32 gdi32)
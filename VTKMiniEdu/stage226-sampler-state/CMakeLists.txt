cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage226 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage226_tests
  Tests/test_stage226.cpp
)
target_include_directories(stage226_tests PRIVATE MiniVTK)
target_link_libraries(stage226_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage226_tests COMMAND stage226_tests)

add_executable(stage226_demo
  Demo/main.cpp
)
target_include_directories(stage226_demo PRIVATE MiniVTK)
target_link_libraries(stage226_demo PRIVATE opengl32 glu32 gdi32)
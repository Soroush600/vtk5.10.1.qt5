cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage318 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage318_tests
  Tests/test_stage318.cpp
)
target_include_directories(stage318_tests PRIVATE MiniVTK)
target_link_libraries(stage318_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage318_tests COMMAND stage318_tests)

add_executable(stage318_demo
  Demo/main.cpp
)
target_include_directories(stage318_demo PRIVATE MiniVTK)
target_link_libraries(stage318_demo PRIVATE opengl32 glu32 gdi32)
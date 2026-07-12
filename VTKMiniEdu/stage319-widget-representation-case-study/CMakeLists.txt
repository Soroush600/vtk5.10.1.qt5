cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage319 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage319_tests
  Tests/test_stage319.cpp
)
target_include_directories(stage319_tests PRIVATE MiniVTK)
target_link_libraries(stage319_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage319_tests COMMAND stage319_tests)

add_executable(stage319_demo
  Demo/main.cpp
)
target_include_directories(stage319_demo PRIVATE MiniVTK)
target_link_libraries(stage319_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage378 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage378_tests
  Tests/test_stage378.cpp
)
target_include_directories(stage378_tests PRIVATE MiniVTK)
target_link_libraries(stage378_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage378_tests COMMAND stage378_tests)

add_executable(stage378_demo
  Demo/main.cpp
)
target_include_directories(stage378_demo PRIVATE MiniVTK)
target_link_libraries(stage378_demo PRIVATE opengl32 glu32 gdi32)
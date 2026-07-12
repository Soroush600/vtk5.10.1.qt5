cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage206 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage206_tests
  Tests/test_stage206.cpp
)
target_include_directories(stage206_tests PRIVATE MiniVTK)
target_link_libraries(stage206_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage206_tests COMMAND stage206_tests)

add_executable(stage206_demo
  Demo/main.cpp
)
target_include_directories(stage206_demo PRIVATE MiniVTK)
target_link_libraries(stage206_demo PRIVATE opengl32 glu32 gdi32)


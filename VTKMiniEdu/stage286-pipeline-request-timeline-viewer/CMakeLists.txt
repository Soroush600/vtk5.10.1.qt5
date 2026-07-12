cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage286 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage286_tests
  Tests/test_stage286.cpp
)
target_include_directories(stage286_tests PRIVATE MiniVTK)
target_link_libraries(stage286_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage286_tests COMMAND stage286_tests)

add_executable(stage286_demo
  Demo/main.cpp
)
target_include_directories(stage286_demo PRIVATE MiniVTK)
target_link_libraries(stage286_demo PRIVATE opengl32 glu32 gdi32)
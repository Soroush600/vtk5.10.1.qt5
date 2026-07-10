cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage157 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage157_tests
  Tests/test_stage157.cpp
)
target_include_directories(stage157_tests PRIVATE MiniVTK)
target_link_libraries(stage157_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage157_tests COMMAND stage157_tests)

add_executable(stage157_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage157_demo PRIVATE MiniVTK)
target_link_libraries(stage157_demo PRIVATE opengl32 glu32 gdi32)

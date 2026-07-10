cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage187 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage187_tests
  Tests/test_stage187.cpp
)
target_include_directories(stage187_tests PRIVATE MiniVTK)
target_link_libraries(stage187_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage187_tests COMMAND stage187_tests)

add_executable(stage187_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage187_demo PRIVATE MiniVTK)
target_link_libraries(stage187_demo PRIVATE opengl32 glu32 gdi32)

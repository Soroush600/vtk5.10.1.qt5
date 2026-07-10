cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage9 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage09_tests
  Tests/test_stage09.cpp
)
target_include_directories(stage09_tests PRIVATE MiniVTK)
add_test(NAME stage09_tests COMMAND stage09_tests)

add_executable(stage09_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage09_demo PRIVATE MiniVTK)
target_link_libraries(stage09_demo PRIVATE opengl32 glu32 gdi32)

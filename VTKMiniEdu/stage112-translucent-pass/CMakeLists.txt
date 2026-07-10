cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage112 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage112_tests
  Tests/test_stage112.cpp
)
target_include_directories(stage112_tests PRIVATE MiniVTK)
target_link_libraries(stage112_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage112_tests COMMAND stage112_tests)

add_executable(stage112_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage112_demo PRIVATE MiniVTK)
target_link_libraries(stage112_demo PRIVATE opengl32 glu32 gdi32)

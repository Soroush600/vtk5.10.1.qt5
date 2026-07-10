cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage131 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage131_tests
  Tests/test_stage131.cpp
)
target_include_directories(stage131_tests PRIVATE MiniVTK)
target_link_libraries(stage131_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage131_tests COMMAND stage131_tests)

add_executable(stage131_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage131_demo PRIVATE MiniVTK)
target_link_libraries(stage131_demo PRIVATE opengl32 glu32 gdi32)

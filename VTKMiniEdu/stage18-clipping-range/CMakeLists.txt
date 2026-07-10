cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage18 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage18_tests
  Tests/test_stage18.cpp
)
target_include_directories(stage18_tests PRIVATE MiniVTK)
target_link_libraries(stage18_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage18_tests COMMAND stage18_tests)

add_executable(stage18_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage18_demo PRIVATE MiniVTK)
target_link_libraries(stage18_demo PRIVATE opengl32 glu32 gdi32)

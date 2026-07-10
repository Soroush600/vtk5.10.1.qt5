cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage176 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage176_tests
  Tests/test_stage176.cpp
)
target_include_directories(stage176_tests PRIVATE MiniVTK)
target_link_libraries(stage176_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage176_tests COMMAND stage176_tests)

add_executable(stage176_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage176_demo PRIVATE MiniVTK)
target_link_libraries(stage176_demo PRIVATE opengl32 glu32 gdi32)

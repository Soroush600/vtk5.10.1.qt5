cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage102 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage102_tests
  Tests/test_stage102.cpp
)
target_include_directories(stage102_tests PRIVATE MiniVTK)
target_link_libraries(stage102_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage102_tests COMMAND stage102_tests)

add_executable(stage102_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage102_demo PRIVATE MiniVTK)
target_link_libraries(stage102_demo PRIVATE opengl32 glu32 gdi32)

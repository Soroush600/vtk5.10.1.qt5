cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage07_tests
  Tests/test_stage07.cpp
)
target_include_directories(stage07_tests PRIVATE MiniVTK)
add_test(NAME stage07_tests COMMAND stage07_tests)

add_executable(stage07_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage07_demo PRIVATE MiniVTK)
target_link_libraries(stage07_demo PRIVATE opengl32 glu32 gdi32)

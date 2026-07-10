cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage67 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage67_tests
  Tests/test_stage67.cpp
)
target_include_directories(stage67_tests PRIVATE MiniVTK)
target_link_libraries(stage67_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage67_tests COMMAND stage67_tests)

add_executable(stage67_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage67_demo PRIVATE MiniVTK)
target_link_libraries(stage67_demo PRIVATE opengl32 glu32 gdi32)

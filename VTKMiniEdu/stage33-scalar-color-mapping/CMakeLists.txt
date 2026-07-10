cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage33 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage33_tests
  Tests/test_stage33.cpp
)
target_include_directories(stage33_tests PRIVATE MiniVTK)
target_link_libraries(stage33_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage33_tests COMMAND stage33_tests)

add_executable(stage33_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage33_demo PRIVATE MiniVTK)
target_link_libraries(stage33_demo PRIVATE opengl32 glu32 gdi32)

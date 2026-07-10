cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage29 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage29_tests
  Tests/test_stage29.cpp
)
target_include_directories(stage29_tests PRIVATE MiniVTK)
target_link_libraries(stage29_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage29_tests COMMAND stage29_tests)

add_executable(stage29_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage29_demo PRIVATE MiniVTK)
target_link_libraries(stage29_demo PRIVATE opengl32 glu32 gdi32)

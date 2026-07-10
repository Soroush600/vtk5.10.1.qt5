cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage74 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage74_tests
  Tests/test_stage74.cpp
)
target_include_directories(stage74_tests PRIVATE MiniVTK)
target_link_libraries(stage74_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage74_tests COMMAND stage74_tests)

add_executable(stage74_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage74_demo PRIVATE MiniVTK)
target_link_libraries(stage74_demo PRIVATE opengl32 glu32 gdi32)

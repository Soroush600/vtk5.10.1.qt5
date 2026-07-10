cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage73 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage73_tests
  Tests/test_stage73.cpp
)
target_include_directories(stage73_tests PRIVATE MiniVTK)
target_link_libraries(stage73_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage73_tests COMMAND stage73_tests)

add_executable(stage73_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage73_demo PRIVATE MiniVTK)
target_link_libraries(stage73_demo PRIVATE opengl32 glu32 gdi32)

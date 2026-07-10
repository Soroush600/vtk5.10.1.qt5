cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage62 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage62_tests
  Tests/test_stage62.cpp
)
target_include_directories(stage62_tests PRIVATE MiniVTK)
target_link_libraries(stage62_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage62_tests COMMAND stage62_tests)

add_executable(stage62_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage62_demo PRIVATE MiniVTK)
target_link_libraries(stage62_demo PRIVATE opengl32 glu32 gdi32)

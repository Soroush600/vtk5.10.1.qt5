cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage59 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage59_tests
  Tests/test_stage59.cpp
)
target_include_directories(stage59_tests PRIVATE MiniVTK)
target_link_libraries(stage59_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage59_tests COMMAND stage59_tests)

add_executable(stage59_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage59_demo PRIVATE MiniVTK)
target_link_libraries(stage59_demo PRIVATE opengl32 glu32 gdi32)

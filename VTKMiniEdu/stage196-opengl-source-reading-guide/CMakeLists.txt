cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage196 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage196_tests
  Tests/test_stage196.cpp
)
target_include_directories(stage196_tests PRIVATE MiniVTK)
target_link_libraries(stage196_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage196_tests COMMAND stage196_tests)

add_executable(stage196_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage196_demo PRIVATE MiniVTK)
target_link_libraries(stage196_demo PRIVATE opengl32 glu32 gdi32)

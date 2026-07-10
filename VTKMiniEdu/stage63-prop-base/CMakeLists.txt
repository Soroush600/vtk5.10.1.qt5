cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage63 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage63_tests
  Tests/test_stage63.cpp
)
target_include_directories(stage63_tests PRIVATE MiniVTK)
target_link_libraries(stage63_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage63_tests COMMAND stage63_tests)

add_executable(stage63_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage63_demo PRIVATE MiniVTK)
target_link_libraries(stage63_demo PRIVATE opengl32 glu32 gdi32)

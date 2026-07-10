cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage47 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage47_tests
  Tests/test_stage47.cpp
)
target_include_directories(stage47_tests PRIVATE MiniVTK)
target_link_libraries(stage47_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage47_tests COMMAND stage47_tests)

add_executable(stage47_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage47_demo PRIVATE MiniVTK)
target_link_libraries(stage47_demo PRIVATE opengl32 glu32 gdi32)

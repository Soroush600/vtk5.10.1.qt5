cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage140 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage140_tests
  Tests/test_stage140.cpp
)
target_include_directories(stage140_tests PRIVATE MiniVTK)
target_link_libraries(stage140_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage140_tests COMMAND stage140_tests)

add_executable(stage140_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage140_demo PRIVATE MiniVTK)
target_link_libraries(stage140_demo PRIVATE opengl32 glu32 gdi32)

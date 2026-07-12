cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage275 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage275_tests
  Tests/test_stage275.cpp
)
target_include_directories(stage275_tests PRIVATE MiniVTK)
target_link_libraries(stage275_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage275_tests COMMAND stage275_tests)

add_executable(stage275_demo
  Demo/main.cpp
)
target_include_directories(stage275_demo PRIVATE MiniVTK)
target_link_libraries(stage275_demo PRIVATE opengl32 glu32 gdi32)
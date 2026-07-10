cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage51 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage51_tests
  Tests/test_stage51.cpp
)
target_include_directories(stage51_tests PRIVATE MiniVTK)
target_link_libraries(stage51_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage51_tests COMMAND stage51_tests)

add_executable(stage51_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage51_demo PRIVATE MiniVTK)
target_link_libraries(stage51_demo PRIVATE opengl32 glu32 gdi32)

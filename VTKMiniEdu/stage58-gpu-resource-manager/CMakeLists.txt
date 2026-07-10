cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage58 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage58_tests
  Tests/test_stage58.cpp
)
target_include_directories(stage58_tests PRIVATE MiniVTK)
target_link_libraries(stage58_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage58_tests COMMAND stage58_tests)

add_executable(stage58_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage58_demo PRIVATE MiniVTK)
target_link_libraries(stage58_demo PRIVATE opengl32 glu32 gdi32)

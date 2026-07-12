cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage242 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage242_tests
  Tests/test_stage242.cpp
)
target_include_directories(stage242_tests PRIVATE MiniVTK)
target_link_libraries(stage242_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage242_tests COMMAND stage242_tests)

add_executable(stage242_demo
  Demo/main.cpp
)
target_include_directories(stage242_demo PRIVATE MiniVTK)
target_link_libraries(stage242_demo PRIVATE opengl32 glu32 gdi32)
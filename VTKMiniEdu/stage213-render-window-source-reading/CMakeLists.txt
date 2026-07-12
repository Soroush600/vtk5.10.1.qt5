cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage213 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage213_tests
  Tests/test_stage213.cpp
)
target_include_directories(stage213_tests PRIVATE MiniVTK)
target_link_libraries(stage213_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage213_tests COMMAND stage213_tests)

add_executable(stage213_demo
  Demo/main.cpp
)
target_include_directories(stage213_demo PRIVATE MiniVTK)
target_link_libraries(stage213_demo PRIVATE opengl32 glu32 gdi32)


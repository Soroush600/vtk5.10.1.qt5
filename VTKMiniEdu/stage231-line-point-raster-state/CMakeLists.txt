cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage231 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage231_tests
  Tests/test_stage231.cpp
)
target_include_directories(stage231_tests PRIVATE MiniVTK)
target_link_libraries(stage231_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage231_tests COMMAND stage231_tests)

add_executable(stage231_demo
  Demo/main.cpp
)
target_include_directories(stage231_demo PRIVATE MiniVTK)
target_link_libraries(stage231_demo PRIVATE opengl32 glu32 gdi32)
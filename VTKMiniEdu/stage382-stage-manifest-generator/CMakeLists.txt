cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage382 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage382_tests
  Tests/test_stage382.cpp
)
target_include_directories(stage382_tests PRIVATE MiniVTK)
target_link_libraries(stage382_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage382_tests COMMAND stage382_tests)

add_executable(stage382_demo
  Demo/main.cpp
)
target_include_directories(stage382_demo PRIVATE MiniVTK)
target_link_libraries(stage382_demo PRIVATE opengl32 glu32 gdi32)
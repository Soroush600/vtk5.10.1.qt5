cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage334 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage334_tests
  Tests/test_stage334.cpp
)
target_include_directories(stage334_tests PRIVATE MiniVTK)
target_link_libraries(stage334_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage334_tests COMMAND stage334_tests)

add_executable(stage334_demo
  Demo/main.cpp
)
target_include_directories(stage334_demo PRIVATE MiniVTK)
target_link_libraries(stage334_demo PRIVATE opengl32 glu32 gdi32)
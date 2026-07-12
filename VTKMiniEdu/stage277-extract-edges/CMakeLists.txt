cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage277 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage277_tests
  Tests/test_stage277.cpp
)
target_include_directories(stage277_tests PRIVATE MiniVTK)
target_link_libraries(stage277_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage277_tests COMMAND stage277_tests)

add_executable(stage277_demo
  Demo/main.cpp
)
target_include_directories(stage277_demo PRIVATE MiniVTK)
target_link_libraries(stage277_demo PRIVATE opengl32 glu32 gdi32)
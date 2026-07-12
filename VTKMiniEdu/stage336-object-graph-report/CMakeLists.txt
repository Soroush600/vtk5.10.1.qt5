cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage336 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage336_tests
  Tests/test_stage336.cpp
)
target_include_directories(stage336_tests PRIVATE MiniVTK)
target_link_libraries(stage336_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage336_tests COMMAND stage336_tests)

add_executable(stage336_demo
  Demo/main.cpp
)
target_include_directories(stage336_demo PRIVATE MiniVTK)
target_link_libraries(stage336_demo PRIVATE opengl32 glu32 gdi32)
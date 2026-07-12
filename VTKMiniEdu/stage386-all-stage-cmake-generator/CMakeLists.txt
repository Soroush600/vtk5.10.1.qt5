cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage386 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage386_tests
  Tests/test_stage386.cpp
)
target_include_directories(stage386_tests PRIVATE MiniVTK)
target_link_libraries(stage386_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage386_tests COMMAND stage386_tests)

add_executable(stage386_demo
  Demo/main.cpp
)
target_include_directories(stage386_demo PRIVATE MiniVTK)
target_link_libraries(stage386_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage366 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage366_tests
  Tests/test_stage366.cpp
)
target_include_directories(stage366_tests PRIVATE MiniVTK)
target_link_libraries(stage366_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage366_tests COMMAND stage366_tests)

add_executable(stage366_demo
  Demo/main.cpp
)
target_include_directories(stage366_demo PRIVATE MiniVTK)
target_link_libraries(stage366_demo PRIVATE opengl32 glu32 gdi32)
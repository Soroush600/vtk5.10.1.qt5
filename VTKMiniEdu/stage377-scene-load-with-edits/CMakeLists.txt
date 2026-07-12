cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage377 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage377_tests
  Tests/test_stage377.cpp
)
target_include_directories(stage377_tests PRIVATE MiniVTK)
target_link_libraries(stage377_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage377_tests COMMAND stage377_tests)

add_executable(stage377_demo
  Demo/main.cpp
)
target_include_directories(stage377_demo PRIVATE MiniVTK)
target_link_libraries(stage377_demo PRIVATE opengl32 glu32 gdi32)
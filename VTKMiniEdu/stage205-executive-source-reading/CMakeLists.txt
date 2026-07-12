cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage205 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage205_tests
  Tests/test_stage205.cpp
)
target_include_directories(stage205_tests PRIVATE MiniVTK)
target_link_libraries(stage205_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage205_tests COMMAND stage205_tests)

add_executable(stage205_demo
  Demo/main.cpp
)
target_include_directories(stage205_demo PRIVATE MiniVTK)
target_link_libraries(stage205_demo PRIVATE opengl32 glu32 gdi32)


cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage245 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage245_tests
  Tests/test_stage245.cpp
)
target_include_directories(stage245_tests PRIVATE MiniVTK)
target_link_libraries(stage245_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage245_tests COMMAND stage245_tests)

add_executable(stage245_demo
  Demo/main.cpp
)
target_include_directories(stage245_demo PRIVATE MiniVTK)
target_link_libraries(stage245_demo PRIVATE opengl32 glu32 gdi32)
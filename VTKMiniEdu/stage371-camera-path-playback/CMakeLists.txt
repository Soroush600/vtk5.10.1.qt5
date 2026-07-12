cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage371 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage371_tests
  Tests/test_stage371.cpp
)
target_include_directories(stage371_tests PRIVATE MiniVTK)
target_link_libraries(stage371_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage371_tests COMMAND stage371_tests)

add_executable(stage371_demo
  Demo/main.cpp
)
target_include_directories(stage371_demo PRIVATE MiniVTK)
target_link_libraries(stage371_demo PRIVATE opengl32 glu32 gdi32)
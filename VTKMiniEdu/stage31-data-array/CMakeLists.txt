cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage31 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage31_tests
  Tests/test_stage31.cpp
)
target_include_directories(stage31_tests PRIVATE MiniVTK)
target_link_libraries(stage31_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage31_tests COMMAND stage31_tests)

add_executable(stage31_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage31_demo PRIVATE MiniVTK)
target_link_libraries(stage31_demo PRIVATE opengl32 glu32 gdi32)

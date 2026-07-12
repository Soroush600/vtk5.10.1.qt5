cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage260 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage260_tests
  Tests/test_stage260.cpp
)
target_include_directories(stage260_tests PRIVATE MiniVTK)
target_link_libraries(stage260_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage260_tests COMMAND stage260_tests)

add_executable(stage260_demo
  Demo/main.cpp
)
target_include_directories(stage260_demo PRIVATE MiniVTK)
target_link_libraries(stage260_demo PRIVATE opengl32 glu32 gdi32)
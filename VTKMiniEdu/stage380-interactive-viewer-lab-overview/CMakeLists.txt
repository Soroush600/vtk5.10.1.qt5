cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage380 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage380_tests
  Tests/test_stage380.cpp
)
target_include_directories(stage380_tests PRIVATE MiniVTK)
target_link_libraries(stage380_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage380_tests COMMAND stage380_tests)

add_executable(stage380_demo
  Demo/main.cpp
)
target_include_directories(stage380_demo PRIVATE MiniVTK)
target_link_libraries(stage380_demo PRIVATE opengl32 glu32 gdi32)
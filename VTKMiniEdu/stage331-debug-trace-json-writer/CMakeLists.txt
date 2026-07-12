cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage331 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage331_tests
  Tests/test_stage331.cpp
)
target_include_directories(stage331_tests PRIVATE MiniVTK)
target_link_libraries(stage331_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage331_tests COMMAND stage331_tests)

add_executable(stage331_demo
  Demo/main.cpp
)
target_include_directories(stage331_demo PRIVATE MiniVTK)
target_link_libraries(stage331_demo PRIVATE opengl32 glu32 gdi32)
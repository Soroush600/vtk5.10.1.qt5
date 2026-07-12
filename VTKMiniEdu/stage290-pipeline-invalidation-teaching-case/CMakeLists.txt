cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage290 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage290_tests
  Tests/test_stage290.cpp
)
target_include_directories(stage290_tests PRIVATE MiniVTK)
target_link_libraries(stage290_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage290_tests COMMAND stage290_tests)

add_executable(stage290_demo
  Demo/main.cpp
)
target_include_directories(stage290_demo PRIVATE MiniVTK)
target_link_libraries(stage290_demo PRIVATE opengl32 glu32 gdi32)
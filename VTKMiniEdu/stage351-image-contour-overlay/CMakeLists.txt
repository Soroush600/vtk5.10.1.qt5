cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage351 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage351_tests
  Tests/test_stage351.cpp
)
target_include_directories(stage351_tests PRIVATE MiniVTK)
target_link_libraries(stage351_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage351_tests COMMAND stage351_tests)

add_executable(stage351_demo
  Demo/main.cpp
)
target_include_directories(stage351_demo PRIVATE MiniVTK)
target_link_libraries(stage351_demo PRIVATE opengl32 glu32 gdi32)
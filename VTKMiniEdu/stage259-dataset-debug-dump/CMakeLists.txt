cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage259 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage259_tests
  Tests/test_stage259.cpp
)
target_include_directories(stage259_tests PRIVATE MiniVTK)
target_link_libraries(stage259_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage259_tests COMMAND stage259_tests)

add_executable(stage259_demo
  Demo/main.cpp
)
target_include_directories(stage259_demo PRIVATE MiniVTK)
target_link_libraries(stage259_demo PRIVATE opengl32 glu32 gdi32)
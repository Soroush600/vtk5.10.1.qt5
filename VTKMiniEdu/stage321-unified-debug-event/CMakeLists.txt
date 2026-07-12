cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage321 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage321_tests
  Tests/test_stage321.cpp
)
target_include_directories(stage321_tests PRIVATE MiniVTK)
target_link_libraries(stage321_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage321_tests COMMAND stage321_tests)

add_executable(stage321_demo
  Demo/main.cpp
)
target_include_directories(stage321_demo PRIVATE MiniVTK)
target_link_libraries(stage321_demo PRIVATE opengl32 glu32 gdi32)
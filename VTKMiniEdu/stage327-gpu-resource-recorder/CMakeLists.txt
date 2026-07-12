cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage327 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage327_tests
  Tests/test_stage327.cpp
)
target_include_directories(stage327_tests PRIVATE MiniVTK)
target_link_libraries(stage327_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage327_tests COMMAND stage327_tests)

add_executable(stage327_demo
  Demo/main.cpp
)
target_include_directories(stage327_demo PRIVATE MiniVTK)
target_link_libraries(stage327_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage305 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage305_tests
  Tests/test_stage305.cpp
)
target_include_directories(stage305_tests PRIVATE MiniVTK)
target_link_libraries(stage305_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage305_tests COMMAND stage305_tests)

add_executable(stage305_demo
  Demo/main.cpp
)
target_include_directories(stage305_demo PRIVATE MiniVTK)
target_link_libraries(stage305_demo PRIVATE opengl32 glu32 gdi32)
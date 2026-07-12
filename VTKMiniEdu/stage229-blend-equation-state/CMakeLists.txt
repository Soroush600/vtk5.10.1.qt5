cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage229 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage229_tests
  Tests/test_stage229.cpp
)
target_include_directories(stage229_tests PRIVATE MiniVTK)
target_link_libraries(stage229_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage229_tests COMMAND stage229_tests)

add_executable(stage229_demo
  Demo/main.cpp
)
target_include_directories(stage229_demo PRIVATE MiniVTK)
target_link_libraries(stage229_demo PRIVATE opengl32 glu32 gdi32)
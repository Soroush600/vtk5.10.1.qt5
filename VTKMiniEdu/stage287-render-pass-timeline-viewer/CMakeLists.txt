cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage287 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage287_tests
  Tests/test_stage287.cpp
)
target_include_directories(stage287_tests PRIVATE MiniVTK)
target_link_libraries(stage287_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage287_tests COMMAND stage287_tests)

add_executable(stage287_demo
  Demo/main.cpp
)
target_include_directories(stage287_demo PRIVATE MiniVTK)
target_link_libraries(stage287_demo PRIVATE opengl32 glu32 gdi32)
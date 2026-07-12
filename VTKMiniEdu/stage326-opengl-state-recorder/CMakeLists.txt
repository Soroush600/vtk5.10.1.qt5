cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage326 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage326_tests
  Tests/test_stage326.cpp
)
target_include_directories(stage326_tests PRIVATE MiniVTK)
target_link_libraries(stage326_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage326_tests COMMAND stage326_tests)

add_executable(stage326_demo
  Demo/main.cpp
)
target_include_directories(stage326_demo PRIVATE MiniVTK)
target_link_libraries(stage326_demo PRIVATE opengl32 glu32 gdi32)
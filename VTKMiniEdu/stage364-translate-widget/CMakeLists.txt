cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage364 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage364_tests
  Tests/test_stage364.cpp
)
target_include_directories(stage364_tests PRIVATE MiniVTK)
target_link_libraries(stage364_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage364_tests COMMAND stage364_tests)

add_executable(stage364_demo
  Demo/main.cpp
)
target_include_directories(stage364_demo PRIVATE MiniVTK)
target_link_libraries(stage364_demo PRIVATE opengl32 glu32 gdi32)
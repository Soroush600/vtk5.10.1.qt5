cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage227 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage227_tests
  Tests/test_stage227.cpp
)
target_include_directories(stage227_tests PRIVATE MiniVTK)
target_link_libraries(stage227_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage227_tests COMMAND stage227_tests)

add_executable(stage227_demo
  Demo/main.cpp
)
target_include_directories(stage227_demo PRIVATE MiniVTK)
target_link_libraries(stage227_demo PRIVATE opengl32 glu32 gdi32)
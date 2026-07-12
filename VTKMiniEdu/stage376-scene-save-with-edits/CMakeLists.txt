cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage376 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage376_tests
  Tests/test_stage376.cpp
)
target_include_directories(stage376_tests PRIVATE MiniVTK)
target_link_libraries(stage376_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage376_tests COMMAND stage376_tests)

add_executable(stage376_demo
  Demo/main.cpp
)
target_include_directories(stage376_demo PRIVATE MiniVTK)
target_link_libraries(stage376_demo PRIVATE opengl32 glu32 gdi32)
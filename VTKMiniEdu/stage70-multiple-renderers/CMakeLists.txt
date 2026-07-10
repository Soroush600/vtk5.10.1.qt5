cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage70 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage70_tests
  Tests/test_stage70.cpp
)
target_include_directories(stage70_tests PRIVATE MiniVTK)
target_link_libraries(stage70_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage70_tests COMMAND stage70_tests)

add_executable(stage70_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage70_demo PRIVATE MiniVTK)
target_link_libraries(stage70_demo PRIVATE opengl32 glu32 gdi32)

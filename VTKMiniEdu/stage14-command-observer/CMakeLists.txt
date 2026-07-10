cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage14 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage14_tests
  Tests/test_stage14.cpp
)
target_include_directories(stage14_tests PRIVATE MiniVTK)
target_link_libraries(stage14_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage14_tests COMMAND stage14_tests)

add_executable(stage14_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage14_demo PRIVATE MiniVTK)
target_link_libraries(stage14_demo PRIVATE opengl32 glu32 gdi32)

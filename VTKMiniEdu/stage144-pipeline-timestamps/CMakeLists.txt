cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage144 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage144_tests
  Tests/test_stage144.cpp
)
target_include_directories(stage144_tests PRIVATE MiniVTK)
target_link_libraries(stage144_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage144_tests COMMAND stage144_tests)

add_executable(stage144_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage144_demo PRIVATE MiniVTK)
target_link_libraries(stage144_demo PRIVATE opengl32 glu32 gdi32)

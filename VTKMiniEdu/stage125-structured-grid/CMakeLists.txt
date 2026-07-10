cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage125 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage125_tests
  Tests/test_stage125.cpp
)
target_include_directories(stage125_tests PRIVATE MiniVTK)
target_link_libraries(stage125_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage125_tests COMMAND stage125_tests)

add_executable(stage125_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage125_demo PRIVATE MiniVTK)
target_link_libraries(stage125_demo PRIVATE opengl32 glu32 gdi32)

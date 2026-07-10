cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage34 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage34_tests
  Tests/test_stage34.cpp
)
target_include_directories(stage34_tests PRIVATE MiniVTK)
target_link_libraries(stage34_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage34_tests COMMAND stage34_tests)

add_executable(stage34_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage34_demo PRIVATE MiniVTK)
target_link_libraries(stage34_demo PRIVATE opengl32 glu32 gdi32)

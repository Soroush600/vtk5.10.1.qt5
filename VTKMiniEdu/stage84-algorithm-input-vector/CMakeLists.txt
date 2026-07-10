cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage84 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage84_tests
  Tests/test_stage84.cpp
)
target_include_directories(stage84_tests PRIVATE MiniVTK)
target_link_libraries(stage84_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage84_tests COMMAND stage84_tests)

add_executable(stage84_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage84_demo PRIVATE MiniVTK)
target_link_libraries(stage84_demo PRIVATE opengl32 glu32 gdi32)

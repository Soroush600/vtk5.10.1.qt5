cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage214 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage214_tests
  Tests/test_stage214.cpp
)
target_include_directories(stage214_tests PRIVATE MiniVTK)
target_link_libraries(stage214_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage214_tests COMMAND stage214_tests)

add_executable(stage214_demo
  Demo/main.cpp
)
target_include_directories(stage214_demo PRIVATE MiniVTK)
target_link_libraries(stage214_demo PRIVATE opengl32 glu32 gdi32)


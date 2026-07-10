cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage163 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage163_tests
  Tests/test_stage163.cpp
)
target_include_directories(stage163_tests PRIVATE MiniVTK)
target_link_libraries(stage163_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage163_tests COMMAND stage163_tests)

add_executable(stage163_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage163_demo PRIVATE MiniVTK)
target_link_libraries(stage163_demo PRIVATE opengl32 glu32 gdi32)

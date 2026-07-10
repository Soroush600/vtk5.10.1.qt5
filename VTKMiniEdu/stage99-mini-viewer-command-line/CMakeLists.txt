cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage99 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage99_tests
  Tests/test_stage99.cpp
)
target_include_directories(stage99_tests PRIVATE MiniVTK)
target_link_libraries(stage99_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage99_tests COMMAND stage99_tests)

add_executable(stage99_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage99_demo PRIVATE MiniVTK)
target_link_libraries(stage99_demo PRIVATE opengl32 glu32 gdi32)

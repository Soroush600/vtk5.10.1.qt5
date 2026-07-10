cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage44 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage44_tests
  Tests/test_stage44.cpp
)
target_include_directories(stage44_tests PRIVATE MiniVTK)
target_link_libraries(stage44_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage44_tests COMMAND stage44_tests)

add_executable(stage44_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage44_demo PRIVATE MiniVTK)
target_link_libraries(stage44_demo PRIVATE opengl32 glu32 gdi32)

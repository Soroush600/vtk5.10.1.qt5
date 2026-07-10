cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage86 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage86_tests
  Tests/test_stage86.cpp
)
target_include_directories(stage86_tests PRIVATE MiniVTK)
target_link_libraries(stage86_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage86_tests COMMAND stage86_tests)

add_executable(stage86_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage86_demo PRIVATE MiniVTK)
target_link_libraries(stage86_demo PRIVATE opengl32 glu32 gdi32)

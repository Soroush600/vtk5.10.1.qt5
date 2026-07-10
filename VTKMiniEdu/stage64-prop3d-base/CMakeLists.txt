cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage64 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage64_tests
  Tests/test_stage64.cpp
)
target_include_directories(stage64_tests PRIVATE MiniVTK)
target_link_libraries(stage64_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage64_tests COMMAND stage64_tests)

add_executable(stage64_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage64_demo PRIVATE MiniVTK)
target_link_libraries(stage64_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage178 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage178_tests
  Tests/test_stage178.cpp
)
target_include_directories(stage178_tests PRIVATE MiniVTK)
target_link_libraries(stage178_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage178_tests COMMAND stage178_tests)

add_executable(stage178_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage178_demo PRIVATE MiniVTK)
target_link_libraries(stage178_demo PRIVATE opengl32 glu32 gdi32)

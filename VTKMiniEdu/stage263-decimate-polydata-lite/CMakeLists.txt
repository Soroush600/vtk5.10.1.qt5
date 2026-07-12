cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage263 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage263_tests
  Tests/test_stage263.cpp
)
target_include_directories(stage263_tests PRIVATE MiniVTK)
target_link_libraries(stage263_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage263_tests COMMAND stage263_tests)

add_executable(stage263_demo
  Demo/main.cpp
)
target_include_directories(stage263_demo PRIVATE MiniVTK)
target_link_libraries(stage263_demo PRIVATE opengl32 glu32 gdi32)
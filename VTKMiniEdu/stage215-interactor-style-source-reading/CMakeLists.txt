cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage215 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage215_tests
  Tests/test_stage215.cpp
)
target_include_directories(stage215_tests PRIVATE MiniVTK)
target_link_libraries(stage215_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage215_tests COMMAND stage215_tests)

add_executable(stage215_demo
  Demo/main.cpp
)
target_include_directories(stage215_demo PRIVATE MiniVTK)
target_link_libraries(stage215_demo PRIVATE opengl32 glu32 gdi32)


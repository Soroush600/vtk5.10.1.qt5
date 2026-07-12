cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage271 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage271_tests
  Tests/test_stage271.cpp
)
target_include_directories(stage271_tests PRIVATE MiniVTK)
target_link_libraries(stage271_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage271_tests COMMAND stage271_tests)

add_executable(stage271_demo
  Demo/main.cpp
)
target_include_directories(stage271_demo PRIVATE MiniVTK)
target_link_libraries(stage271_demo PRIVATE opengl32 glu32 gdi32)
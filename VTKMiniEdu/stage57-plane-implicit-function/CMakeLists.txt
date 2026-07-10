cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage57 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage57_tests
  Tests/test_stage57.cpp
)
target_include_directories(stage57_tests PRIVATE MiniVTK)
target_link_libraries(stage57_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage57_tests COMMAND stage57_tests)

add_executable(stage57_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage57_demo PRIVATE MiniVTK)
target_link_libraries(stage57_demo PRIVATE opengl32 glu32 gdi32)

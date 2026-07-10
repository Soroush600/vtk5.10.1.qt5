cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage107 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage107_tests
  Tests/test_stage107.cpp
)
target_include_directories(stage107_tests PRIVATE MiniVTK)
target_link_libraries(stage107_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage107_tests COMMAND stage107_tests)

add_executable(stage107_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage107_demo PRIVATE MiniVTK)
target_link_libraries(stage107_demo PRIVATE opengl32 glu32 gdi32)

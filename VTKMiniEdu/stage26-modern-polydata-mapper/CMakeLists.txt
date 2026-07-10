cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage26 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage26_tests
  Tests/test_stage26.cpp
)
target_include_directories(stage26_tests PRIVATE MiniVTK)
target_link_libraries(stage26_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage26_tests COMMAND stage26_tests)

add_executable(stage26_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage26_demo PRIVATE MiniVTK)
target_link_libraries(stage26_demo PRIVATE opengl32 glu32 gdi32)

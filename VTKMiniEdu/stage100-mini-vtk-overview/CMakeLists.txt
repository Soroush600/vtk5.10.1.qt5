cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage100 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage100_tests
  Tests/test_stage100.cpp
)
target_include_directories(stage100_tests PRIVATE MiniVTK)
target_link_libraries(stage100_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage100_tests COMMAND stage100_tests)

add_executable(stage100_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage100_demo PRIVATE MiniVTK)
target_link_libraries(stage100_demo PRIVATE opengl32 glu32 gdi32)

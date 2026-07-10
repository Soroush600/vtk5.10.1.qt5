cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage78 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage78_tests
  Tests/test_stage78.cpp
)
target_include_directories(stage78_tests PRIVATE MiniVTK)
target_link_libraries(stage78_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage78_tests COMMAND stage78_tests)

add_executable(stage78_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage78_demo PRIVATE MiniVTK)
target_link_libraries(stage78_demo PRIVATE opengl32 glu32 gdi32)

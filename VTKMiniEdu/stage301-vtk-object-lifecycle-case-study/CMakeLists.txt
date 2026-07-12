cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage301 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage301_tests
  Tests/test_stage301.cpp
)
target_include_directories(stage301_tests PRIVATE MiniVTK)
target_link_libraries(stage301_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage301_tests COMMAND stage301_tests)

add_executable(stage301_demo
  Demo/main.cpp
)
target_include_directories(stage301_demo PRIVATE MiniVTK)
target_link_libraries(stage301_demo PRIVATE opengl32 glu32 gdi32)
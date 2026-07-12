cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage344 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage344_tests
  Tests/test_stage344.cpp
)
target_include_directories(stage344_tests PRIVATE MiniVTK)
target_link_libraries(stage344_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage344_tests COMMAND stage344_tests)

add_executable(stage344_demo
  Demo/main.cpp
)
target_include_directories(stage344_demo PRIVATE MiniVTK)
target_link_libraries(stage344_demo PRIVATE opengl32 glu32 gdi32)
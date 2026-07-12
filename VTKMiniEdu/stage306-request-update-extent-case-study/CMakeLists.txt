cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage306 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage306_tests
  Tests/test_stage306.cpp
)
target_include_directories(stage306_tests PRIVATE MiniVTK)
target_link_libraries(stage306_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage306_tests COMMAND stage306_tests)

add_executable(stage306_demo
  Demo/main.cpp
)
target_include_directories(stage306_demo PRIVATE MiniVTK)
target_link_libraries(stage306_demo PRIVATE opengl32 glu32 gdi32)
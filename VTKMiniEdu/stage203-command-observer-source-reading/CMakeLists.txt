cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage203 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage203_tests
  Tests/test_stage203.cpp
)
target_include_directories(stage203_tests PRIVATE MiniVTK)
target_link_libraries(stage203_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage203_tests COMMAND stage203_tests)

add_executable(stage203_demo
  Demo/main.cpp
)
target_include_directories(stage203_demo PRIVATE MiniVTK)
target_link_libraries(stage203_demo PRIVATE opengl32 glu32 gdi32)


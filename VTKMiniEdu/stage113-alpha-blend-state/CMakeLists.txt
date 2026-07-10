cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage113 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage113_tests
  Tests/test_stage113.cpp
)
target_include_directories(stage113_tests PRIVATE MiniVTK)
target_link_libraries(stage113_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage113_tests COMMAND stage113_tests)

add_executable(stage113_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage113_demo PRIVATE MiniVTK)
target_link_libraries(stage113_demo PRIVATE opengl32 glu32 gdi32)

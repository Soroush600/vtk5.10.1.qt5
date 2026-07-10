cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage93 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage93_tests
  Tests/test_stage93.cpp
)
target_include_directories(stage93_tests PRIVATE MiniVTK)
target_link_libraries(stage93_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage93_tests COMMAND stage93_tests)

add_executable(stage93_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage93_demo PRIVATE MiniVTK)
target_link_libraries(stage93_demo PRIVATE opengl32 glu32 gdi32)

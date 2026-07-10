cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage180 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage180_tests
  Tests/test_stage180.cpp
)
target_include_directories(stage180_tests PRIVATE MiniVTK)
target_link_libraries(stage180_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage180_tests COMMAND stage180_tests)

add_executable(stage180_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage180_demo PRIVATE MiniVTK)
target_link_libraries(stage180_demo PRIVATE opengl32 glu32 gdi32)

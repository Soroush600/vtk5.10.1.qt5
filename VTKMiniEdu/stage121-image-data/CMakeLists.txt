cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage121 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage121_tests
  Tests/test_stage121.cpp
)
target_include_directories(stage121_tests PRIVATE MiniVTK)
target_link_libraries(stage121_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage121_tests COMMAND stage121_tests)

add_executable(stage121_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage121_demo PRIVATE MiniVTK)
target_link_libraries(stage121_demo PRIVATE opengl32 glu32 gdi32)

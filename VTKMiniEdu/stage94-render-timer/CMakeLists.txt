cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage94 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage94_tests
  Tests/test_stage94.cpp
)
target_include_directories(stage94_tests PRIVATE MiniVTK)
target_link_libraries(stage94_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage94_tests COMMAND stage94_tests)

add_executable(stage94_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage94_demo PRIVATE MiniVTK)
target_link_libraries(stage94_demo PRIVATE opengl32 glu32 gdi32)

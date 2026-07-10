cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage127 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage127_tests
  Tests/test_stage127.cpp
)
target_include_directories(stage127_tests PRIVATE MiniVTK)
target_link_libraries(stage127_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage127_tests COMMAND stage127_tests)

add_executable(stage127_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage127_demo PRIVATE MiniVTK)
target_link_libraries(stage127_demo PRIVATE opengl32 glu32 gdi32)

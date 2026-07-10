cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage04_tests
  Tests/test_stage04.cpp
)
target_include_directories(stage04_tests PRIVATE MiniVTK)
add_test(NAME stage04_tests COMMAND stage04_tests)

add_executable(stage04_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage04_demo PRIVATE MiniVTK)
target_link_libraries(stage04_demo PRIVATE opengl32 glu32 gdi32)

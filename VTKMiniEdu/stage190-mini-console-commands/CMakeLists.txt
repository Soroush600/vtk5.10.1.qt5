cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage190 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage190_tests
  Tests/test_stage190.cpp
)
target_include_directories(stage190_tests PRIVATE MiniVTK)
target_link_libraries(stage190_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage190_tests COMMAND stage190_tests)

add_executable(stage190_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage190_demo PRIVATE MiniVTK)
target_link_libraries(stage190_demo PRIVATE opengl32 glu32 gdi32)

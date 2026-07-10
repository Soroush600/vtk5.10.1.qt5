cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage65 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage65_tests
  Tests/test_stage65.cpp
)
target_include_directories(stage65_tests PRIVATE MiniVTK)
target_link_libraries(stage65_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage65_tests COMMAND stage65_tests)

add_executable(stage65_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage65_demo PRIVATE MiniVTK)
target_link_libraries(stage65_demo PRIVATE opengl32 glu32 gdi32)

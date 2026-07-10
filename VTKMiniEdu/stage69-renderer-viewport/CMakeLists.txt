cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage69 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage69_tests
  Tests/test_stage69.cpp
)
target_include_directories(stage69_tests PRIVATE MiniVTK)
target_link_libraries(stage69_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage69_tests COMMAND stage69_tests)

add_executable(stage69_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage69_demo PRIVATE MiniVTK)
target_link_libraries(stage69_demo PRIVATE opengl32 glu32 gdi32)

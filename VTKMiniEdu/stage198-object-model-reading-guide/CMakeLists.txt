cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage198 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage198_tests
  Tests/test_stage198.cpp
)
target_include_directories(stage198_tests PRIVATE MiniVTK)
target_link_libraries(stage198_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage198_tests COMMAND stage198_tests)

add_executable(stage198_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage198_demo PRIVATE MiniVTK)
target_link_libraries(stage198_demo PRIVATE opengl32 glu32 gdi32)

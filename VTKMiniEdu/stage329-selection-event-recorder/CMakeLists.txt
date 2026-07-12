cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage329 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage329_tests
  Tests/test_stage329.cpp
)
target_include_directories(stage329_tests PRIVATE MiniVTK)
target_link_libraries(stage329_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage329_tests COMMAND stage329_tests)

add_executable(stage329_demo
  Demo/main.cpp
)
target_include_directories(stage329_demo PRIVATE MiniVTK)
target_link_libraries(stage329_demo PRIVATE opengl32 glu32 gdi32)
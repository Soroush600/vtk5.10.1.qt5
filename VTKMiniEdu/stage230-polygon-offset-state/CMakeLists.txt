cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage230 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage230_tests
  Tests/test_stage230.cpp
)
target_include_directories(stage230_tests PRIVATE MiniVTK)
target_link_libraries(stage230_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage230_tests COMMAND stage230_tests)

add_executable(stage230_demo
  Demo/main.cpp
)
target_include_directories(stage230_demo PRIVATE MiniVTK)
target_link_libraries(stage230_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage212 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage212_tests
  Tests/test_stage212.cpp
)
target_include_directories(stage212_tests PRIVATE MiniVTK)
target_link_libraries(stage212_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage212_tests COMMAND stage212_tests)

add_executable(stage212_demo
  Demo/main.cpp
)
target_include_directories(stage212_demo PRIVATE MiniVTK)
target_link_libraries(stage212_demo PRIVATE opengl32 glu32 gdi32)


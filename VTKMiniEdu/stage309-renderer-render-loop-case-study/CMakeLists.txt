cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage309 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage309_tests
  Tests/test_stage309.cpp
)
target_include_directories(stage309_tests PRIVATE MiniVTK)
target_link_libraries(stage309_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage309_tests COMMAND stage309_tests)

add_executable(stage309_demo
  Demo/main.cpp
)
target_include_directories(stage309_demo PRIVATE MiniVTK)
target_link_libraries(stage309_demo PRIVATE opengl32 glu32 gdi32)
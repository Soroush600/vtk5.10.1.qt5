cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage370 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage370_tests
  Tests/test_stage370.cpp
)
target_include_directories(stage370_tests PRIVATE MiniVTK)
target_link_libraries(stage370_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage370_tests COMMAND stage370_tests)

add_executable(stage370_demo
  Demo/main.cpp
)
target_include_directories(stage370_demo PRIVATE MiniVTK)
target_link_libraries(stage370_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage362 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage362_tests
  Tests/test_stage362.cpp
)
target_include_directories(stage362_tests PRIVATE MiniVTK)
target_link_libraries(stage362_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage362_tests COMMAND stage362_tests)

add_executable(stage362_demo
  Demo/main.cpp
)
target_include_directories(stage362_demo PRIVATE MiniVTK)
target_link_libraries(stage362_demo PRIVATE opengl32 glu32 gdi32)
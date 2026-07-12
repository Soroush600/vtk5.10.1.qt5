cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage249 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage249_tests
  Tests/test_stage249.cpp
)
target_include_directories(stage249_tests PRIVATE MiniVTK)
target_link_libraries(stage249_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage249_tests COMMAND stage249_tests)

add_executable(stage249_demo
  Demo/main.cpp
)
target_include_directories(stage249_demo PRIVATE MiniVTK)
target_link_libraries(stage249_demo PRIVATE opengl32 glu32 gdi32)
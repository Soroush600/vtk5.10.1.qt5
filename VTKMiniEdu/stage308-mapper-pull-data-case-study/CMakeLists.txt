cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage308 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage308_tests
  Tests/test_stage308.cpp
)
target_include_directories(stage308_tests PRIVATE MiniVTK)
target_link_libraries(stage308_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage308_tests COMMAND stage308_tests)

add_executable(stage308_demo
  Demo/main.cpp
)
target_include_directories(stage308_demo PRIVATE MiniVTK)
target_link_libraries(stage308_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage254 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage254_tests
  Tests/test_stage254.cpp
)
target_include_directories(stage254_tests PRIVATE MiniVTK)
target_link_libraries(stage254_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage254_tests COMMAND stage254_tests)

add_executable(stage254_demo
  Demo/main.cpp
)
target_include_directories(stage254_demo PRIVATE MiniVTK)
target_link_libraries(stage254_demo PRIVATE opengl32 glu32 gdi32)
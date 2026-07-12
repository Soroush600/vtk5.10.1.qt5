cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage395 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage395_tests
  Tests/test_stage395.cpp
)
target_include_directories(stage395_tests PRIVATE MiniVTK)
target_link_libraries(stage395_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage395_tests COMMAND stage395_tests)

add_executable(stage395_demo
  Demo/main.cpp
)
target_include_directories(stage395_demo PRIVATE MiniVTK)
target_link_libraries(stage395_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage396 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage396_tests
  Tests/test_stage396.cpp
)
target_include_directories(stage396_tests PRIVATE MiniVTK)
target_link_libraries(stage396_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage396_tests COMMAND stage396_tests)

add_executable(stage396_demo
  Demo/main.cpp
)
target_include_directories(stage396_demo PRIVATE MiniVTK)
target_link_libraries(stage396_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage307 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage307_tests
  Tests/test_stage307.cpp
)
target_include_directories(stage307_tests PRIVATE MiniVTK)
target_link_libraries(stage307_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage307_tests COMMAND stage307_tests)

add_executable(stage307_demo
  Demo/main.cpp
)
target_include_directories(stage307_demo PRIVATE MiniVTK)
target_link_libraries(stage307_demo PRIVATE opengl32 glu32 gdi32)
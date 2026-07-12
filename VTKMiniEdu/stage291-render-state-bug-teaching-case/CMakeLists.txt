cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage291 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage291_tests
  Tests/test_stage291.cpp
)
target_include_directories(stage291_tests PRIVATE MiniVTK)
target_link_libraries(stage291_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage291_tests COMMAND stage291_tests)

add_executable(stage291_demo
  Demo/main.cpp
)
target_include_directories(stage291_demo PRIVATE MiniVTK)
target_link_libraries(stage291_demo PRIVATE opengl32 glu32 gdi32)
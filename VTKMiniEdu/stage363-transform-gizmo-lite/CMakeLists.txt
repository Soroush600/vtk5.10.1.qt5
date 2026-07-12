cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage363 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage363_tests
  Tests/test_stage363.cpp
)
target_include_directories(stage363_tests PRIVATE MiniVTK)
target_link_libraries(stage363_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage363_tests COMMAND stage363_tests)

add_executable(stage363_demo
  Demo/main.cpp
)
target_include_directories(stage363_demo PRIVATE MiniVTK)
target_link_libraries(stage363_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage201 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage201_tests
  Tests/test_stage201.cpp
)
target_include_directories(stage201_tests PRIVATE MiniVTK)
target_link_libraries(stage201_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage201_tests COMMAND stage201_tests)

add_executable(stage201_demo
  Demo/main.cpp
)
target_include_directories(stage201_demo PRIVATE MiniVTK)
target_link_libraries(stage201_demo PRIVATE opengl32 glu32 gdi32)


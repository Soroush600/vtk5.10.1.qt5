cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage393 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage393_tests
  Tests/test_stage393.cpp
)
target_include_directories(stage393_tests PRIVATE MiniVTK)
target_link_libraries(stage393_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage393_tests COMMAND stage393_tests)

add_executable(stage393_demo
  Demo/main.cpp
)
target_include_directories(stage393_demo PRIVATE MiniVTK)
target_link_libraries(stage393_demo PRIVATE opengl32 glu32 gdi32)
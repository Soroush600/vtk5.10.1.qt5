cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage281 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage281_tests
  Tests/test_stage281.cpp
)
target_include_directories(stage281_tests PRIVATE MiniVTK)
target_link_libraries(stage281_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage281_tests COMMAND stage281_tests)

add_executable(stage281_demo
  Demo/main.cpp
)
target_include_directories(stage281_demo PRIVATE MiniVTK)
target_link_libraries(stage281_demo PRIVATE opengl32 glu32 gdi32)
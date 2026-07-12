cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage241 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage241_tests
  Tests/test_stage241.cpp
)
target_include_directories(stage241_tests PRIVATE MiniVTK)
target_link_libraries(stage241_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage241_tests COMMAND stage241_tests)

add_executable(stage241_demo
  Demo/main.cpp
)
target_include_directories(stage241_demo PRIVATE MiniVTK)
target_link_libraries(stage241_demo PRIVATE opengl32 glu32 gdi32)
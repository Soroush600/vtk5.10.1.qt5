cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage182 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage182_tests
  Tests/test_stage182.cpp
)
target_include_directories(stage182_tests PRIVATE MiniVTK)
target_link_libraries(stage182_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage182_tests COMMAND stage182_tests)

add_executable(stage182_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage182_demo PRIVATE MiniVTK)
target_link_libraries(stage182_demo PRIVATE opengl32 glu32 gdi32)

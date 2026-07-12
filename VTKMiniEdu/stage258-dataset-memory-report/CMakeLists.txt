cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage258 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage258_tests
  Tests/test_stage258.cpp
)
target_include_directories(stage258_tests PRIVATE MiniVTK)
target_link_libraries(stage258_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage258_tests COMMAND stage258_tests)

add_executable(stage258_demo
  Demo/main.cpp
)
target_include_directories(stage258_demo PRIVATE MiniVTK)
target_link_libraries(stage258_demo PRIVATE opengl32 glu32 gdi32)
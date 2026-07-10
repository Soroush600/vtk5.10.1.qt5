cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage87 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage87_tests
  Tests/test_stage87.cpp
)
target_include_directories(stage87_tests PRIVATE MiniVTK)
target_link_libraries(stage87_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage87_tests COMMAND stage87_tests)

add_executable(stage87_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage87_demo PRIVATE MiniVTK)
target_link_libraries(stage87_demo PRIVATE opengl32 glu32 gdi32)

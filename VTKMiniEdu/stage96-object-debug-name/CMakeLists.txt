cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage96 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage96_tests
  Tests/test_stage96.cpp
)
target_include_directories(stage96_tests PRIVATE MiniVTK)
target_link_libraries(stage96_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage96_tests COMMAND stage96_tests)

add_executable(stage96_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage96_demo PRIVATE MiniVTK)
target_link_libraries(stage96_demo PRIVATE opengl32 glu32 gdi32)

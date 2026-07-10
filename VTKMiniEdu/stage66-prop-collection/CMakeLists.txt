cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage66 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage66_tests
  Tests/test_stage66.cpp
)
target_include_directories(stage66_tests PRIVATE MiniVTK)
target_link_libraries(stage66_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage66_tests COMMAND stage66_tests)

add_executable(stage66_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage66_demo PRIVATE MiniVTK)
target_link_libraries(stage66_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage142 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage142_tests
  Tests/test_stage142.cpp
)
target_include_directories(stage142_tests PRIVATE MiniVTK)
target_link_libraries(stage142_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage142_tests COMMAND stage142_tests)

add_executable(stage142_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage142_demo PRIVATE MiniVTK)
target_link_libraries(stage142_demo PRIVATE opengl32 glu32 gdi32)

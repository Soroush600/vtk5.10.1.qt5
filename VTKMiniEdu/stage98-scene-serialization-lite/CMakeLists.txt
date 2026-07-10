cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage98 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage98_tests
  Tests/test_stage98.cpp
)
target_include_directories(stage98_tests PRIVATE MiniVTK)
target_link_libraries(stage98_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage98_tests COMMAND stage98_tests)

add_executable(stage98_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage98_demo PRIVATE MiniVTK)
target_link_libraries(stage98_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage148 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage148_tests
  Tests/test_stage148.cpp
)
target_include_directories(stage148_tests PRIVATE MiniVTK)
target_link_libraries(stage148_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage148_tests COMMAND stage148_tests)

add_executable(stage148_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage148_demo PRIVATE MiniVTK)
target_link_libraries(stage148_demo PRIVATE opengl32 glu32 gdi32)

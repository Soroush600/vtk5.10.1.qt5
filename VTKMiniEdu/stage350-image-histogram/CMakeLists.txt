cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage350 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage350_tests
  Tests/test_stage350.cpp
)
target_include_directories(stage350_tests PRIVATE MiniVTK)
target_link_libraries(stage350_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage350_tests COMMAND stage350_tests)

add_executable(stage350_demo
  Demo/main.cpp
)
target_include_directories(stage350_demo PRIVATE MiniVTK)
target_link_libraries(stage350_demo PRIVATE opengl32 glu32 gdi32)
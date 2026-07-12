cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage218 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage218_tests
  Tests/test_stage218.cpp
)
target_include_directories(stage218_tests PRIVATE MiniVTK)
target_link_libraries(stage218_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage218_tests COMMAND stage218_tests)

add_executable(stage218_demo
  Demo/main.cpp
)
target_include_directories(stage218_demo PRIVATE MiniVTK)
target_link_libraries(stage218_demo PRIVATE opengl32 glu32 gdi32)


cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage256 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage256_tests
  Tests/test_stage256.cpp
)
target_include_directories(stage256_tests PRIVATE MiniVTK)
target_link_libraries(stage256_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage256_tests COMMAND stage256_tests)

add_executable(stage256_demo
  Demo/main.cpp
)
target_include_directories(stage256_demo PRIVATE MiniVTK)
target_link_libraries(stage256_demo PRIVATE opengl32 glu32 gdi32)
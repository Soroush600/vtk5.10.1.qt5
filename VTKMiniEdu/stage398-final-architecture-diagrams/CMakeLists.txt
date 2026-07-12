cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage398 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage398_tests
  Tests/test_stage398.cpp
)
target_include_directories(stage398_tests PRIVATE MiniVTK)
target_link_libraries(stage398_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage398_tests COMMAND stage398_tests)

add_executable(stage398_demo
  Demo/main.cpp
)
target_include_directories(stage398_demo PRIVATE MiniVTK)
target_link_libraries(stage398_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage285 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage285_tests
  Tests/test_stage285.cpp
)
target_include_directories(stage285_tests PRIVATE MiniVTK)
target_link_libraries(stage285_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage285_tests COMMAND stage285_tests)

add_executable(stage285_demo
  Demo/main.cpp
)
target_include_directories(stage285_demo PRIVATE MiniVTK)
target_link_libraries(stage285_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage251 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage251_tests
  Tests/test_stage251.cpp
)
target_include_directories(stage251_tests PRIVATE MiniVTK)
target_link_libraries(stage251_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage251_tests COMMAND stage251_tests)

add_executable(stage251_demo
  Demo/main.cpp
)
target_include_directories(stage251_demo PRIVATE MiniVTK)
target_link_libraries(stage251_demo PRIVATE opengl32 glu32 gdi32)
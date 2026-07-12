cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage234 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage234_tests
  Tests/test_stage234.cpp
)
target_include_directories(stage234_tests PRIVATE MiniVTK)
target_link_libraries(stage234_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage234_tests COMMAND stage234_tests)

add_executable(stage234_demo
  Demo/main.cpp
)
target_include_directories(stage234_demo PRIVATE MiniVTK)
target_link_libraries(stage234_demo PRIVATE opengl32 glu32 gdi32)
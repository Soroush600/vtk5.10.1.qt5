cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage299 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage299_tests
  Tests/test_stage299.cpp
)
target_include_directories(stage299_tests PRIVATE MiniVTK)
target_link_libraries(stage299_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage299_tests COMMAND stage299_tests)

add_executable(stage299_demo
  Demo/main.cpp
)
target_include_directories(stage299_demo PRIVATE MiniVTK)
target_link_libraries(stage299_demo PRIVATE opengl32 glu32 gdi32)
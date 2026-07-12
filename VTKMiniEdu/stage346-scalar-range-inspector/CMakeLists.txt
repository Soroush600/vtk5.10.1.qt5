cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage346 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage346_tests
  Tests/test_stage346.cpp
)
target_include_directories(stage346_tests PRIVATE MiniVTK)
target_link_libraries(stage346_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage346_tests COMMAND stage346_tests)

add_executable(stage346_demo
  Demo/main.cpp
)
target_include_directories(stage346_demo PRIVATE MiniVTK)
target_link_libraries(stage346_demo PRIVATE opengl32 glu32 gdi32)
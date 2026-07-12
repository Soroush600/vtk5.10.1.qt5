cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage397 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage397_tests
  Tests/test_stage397.cpp
)
target_include_directories(stage397_tests PRIVATE MiniVTK)
target_link_libraries(stage397_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage397_tests COMMAND stage397_tests)

add_executable(stage397_demo
  Demo/main.cpp
)
target_include_directories(stage397_demo PRIVATE MiniVTK)
target_link_libraries(stage397_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage338 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage338_tests
  Tests/test_stage338.cpp
)
target_include_directories(stage338_tests PRIVATE MiniVTK)
target_link_libraries(stage338_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage338_tests COMMAND stage338_tests)

add_executable(stage338_demo
  Demo/main.cpp
)
target_include_directories(stage338_demo PRIVATE MiniVTK)
target_link_libraries(stage338_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage340 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage340_tests
  Tests/test_stage340.cpp
)
target_include_directories(stage340_tests PRIVATE MiniVTK)
target_link_libraries(stage340_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage340_tests COMMAND stage340_tests)

add_executable(stage340_demo
  Demo/main.cpp
)
target_include_directories(stage340_demo PRIVATE MiniVTK)
target_link_libraries(stage340_demo PRIVATE opengl32 glu32 gdi32)
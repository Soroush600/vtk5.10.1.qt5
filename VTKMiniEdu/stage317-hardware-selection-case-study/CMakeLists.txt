cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage317 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage317_tests
  Tests/test_stage317.cpp
)
target_include_directories(stage317_tests PRIVATE MiniVTK)
target_link_libraries(stage317_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage317_tests COMMAND stage317_tests)

add_executable(stage317_demo
  Demo/main.cpp
)
target_include_directories(stage317_demo PRIVATE MiniVTK)
target_link_libraries(stage317_demo PRIVATE opengl32 glu32 gdi32)
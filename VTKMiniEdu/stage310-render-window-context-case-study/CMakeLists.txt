cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage310 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage310_tests
  Tests/test_stage310.cpp
)
target_include_directories(stage310_tests PRIVATE MiniVTK)
target_link_libraries(stage310_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage310_tests COMMAND stage310_tests)

add_executable(stage310_demo
  Demo/main.cpp
)
target_include_directories(stage310_demo PRIVATE MiniVTK)
target_link_libraries(stage310_demo PRIVATE opengl32 glu32 gdi32)
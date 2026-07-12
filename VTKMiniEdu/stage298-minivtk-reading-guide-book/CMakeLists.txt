cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage298 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage298_tests
  Tests/test_stage298.cpp
)
target_include_directories(stage298_tests PRIVATE MiniVTK)
target_link_libraries(stage298_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage298_tests COMMAND stage298_tests)

add_executable(stage298_demo
  Demo/main.cpp
)
target_include_directories(stage298_demo PRIVATE MiniVTK)
target_link_libraries(stage298_demo PRIVATE opengl32 glu32 gdi32)
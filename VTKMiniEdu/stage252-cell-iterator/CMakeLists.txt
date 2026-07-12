cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage252 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage252_tests
  Tests/test_stage252.cpp
)
target_include_directories(stage252_tests PRIVATE MiniVTK)
target_link_libraries(stage252_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage252_tests COMMAND stage252_tests)

add_executable(stage252_demo
  Demo/main.cpp
)
target_include_directories(stage252_demo PRIVATE MiniVTK)
target_link_libraries(stage252_demo PRIVATE opengl32 glu32 gdi32)
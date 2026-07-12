cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage356 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage356_tests
  Tests/test_stage356.cpp
)
target_include_directories(stage356_tests PRIVATE MiniVTK)
target_link_libraries(stage356_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage356_tests COMMAND stage356_tests)

add_executable(stage356_demo
  Demo/main.cpp
)
target_include_directories(stage356_demo PRIVATE MiniVTK)
target_link_libraries(stage356_demo PRIVATE opengl32 glu32 gdi32)
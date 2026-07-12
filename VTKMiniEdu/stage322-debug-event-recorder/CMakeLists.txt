cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage322 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage322_tests
  Tests/test_stage322.cpp
)
target_include_directories(stage322_tests PRIVATE MiniVTK)
target_link_libraries(stage322_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage322_tests COMMAND stage322_tests)

add_executable(stage322_demo
  Demo/main.cpp
)
target_include_directories(stage322_demo PRIVATE MiniVTK)
target_link_libraries(stage322_demo PRIVATE opengl32 glu32 gdi32)
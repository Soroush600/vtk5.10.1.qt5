cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage295 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage295_tests
  Tests/test_stage295.cpp
)
target_include_directories(stage295_tests PRIVATE MiniVTK)
target_link_libraries(stage295_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage295_tests COMMAND stage295_tests)

add_executable(stage295_demo
  Demo/main.cpp
)
target_include_directories(stage295_demo PRIVATE MiniVTK)
target_link_libraries(stage295_demo PRIVATE opengl32 glu32 gdi32)
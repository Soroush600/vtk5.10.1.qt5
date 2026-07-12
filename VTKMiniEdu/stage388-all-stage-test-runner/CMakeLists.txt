cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage388 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage388_tests
  Tests/test_stage388.cpp
)
target_include_directories(stage388_tests PRIVATE MiniVTK)
target_link_libraries(stage388_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage388_tests COMMAND stage388_tests)

add_executable(stage388_demo
  Demo/main.cpp
)
target_include_directories(stage388_demo PRIVATE MiniVTK)
target_link_libraries(stage388_demo PRIVATE opengl32 glu32 gdi32)
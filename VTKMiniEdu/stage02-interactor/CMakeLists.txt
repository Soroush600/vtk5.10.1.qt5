cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage2_tests
  Tests/test_stage2.cpp
)
target_include_directories(stage2_tests PRIVATE MiniVTK)
add_test(NAME stage2_tests COMMAND stage2_tests)

add_executable(stage2_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage2_demo PRIVATE MiniVTK)
target_link_libraries(stage2_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage325 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage325_tests
  Tests/test_stage325.cpp
)
target_include_directories(stage325_tests PRIVATE MiniVTK)
target_link_libraries(stage325_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage325_tests COMMAND stage325_tests)

add_executable(stage325_demo
  Demo/main.cpp
)
target_include_directories(stage325_demo PRIVATE MiniVTK)
target_link_libraries(stage325_demo PRIVATE opengl32 glu32 gdi32)
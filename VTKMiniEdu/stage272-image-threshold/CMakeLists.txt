cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage272 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage272_tests
  Tests/test_stage272.cpp
)
target_include_directories(stage272_tests PRIVATE MiniVTK)
target_link_libraries(stage272_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage272_tests COMMAND stage272_tests)

add_executable(stage272_demo
  Demo/main.cpp
)
target_include_directories(stage272_demo PRIVATE MiniVTK)
target_link_libraries(stage272_demo PRIVATE opengl32 glu32 gdi32)
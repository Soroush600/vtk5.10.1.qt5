cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage267 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage267_tests
  Tests/test_stage267.cpp
)
target_include_directories(stage267_tests PRIVATE MiniVTK)
target_link_libraries(stage267_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage267_tests COMMAND stage267_tests)

add_executable(stage267_demo
  Demo/main.cpp
)
target_include_directories(stage267_demo PRIVATE MiniVTK)
target_link_libraries(stage267_demo PRIVATE opengl32 glu32 gdi32)
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage278 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage278_tests
  Tests/test_stage278.cpp
)
target_include_directories(stage278_tests PRIVATE MiniVTK)
target_link_libraries(stage278_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage278_tests COMMAND stage278_tests)

add_executable(stage278_demo
  Demo/main.cpp
)
target_include_directories(stage278_demo PRIVATE MiniVTK)
target_link_libraries(stage278_demo PRIVATE opengl32 glu32 gdi32)
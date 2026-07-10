cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage32 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage32_tests
  Tests/test_stage32.cpp
)
target_include_directories(stage32_tests PRIVATE MiniVTK)
target_link_libraries(stage32_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage32_tests COMMAND stage32_tests)

add_executable(stage32_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage32_demo PRIVATE MiniVTK)
target_link_libraries(stage32_demo PRIVATE opengl32 glu32 gdi32)

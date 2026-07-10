cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage183 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage183_tests
  Tests/test_stage183.cpp
)
target_include_directories(stage183_tests PRIVATE MiniVTK)
target_link_libraries(stage183_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage183_tests COMMAND stage183_tests)

add_executable(stage183_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage183_demo PRIVATE MiniVTK)
target_link_libraries(stage183_demo PRIVATE opengl32 glu32 gdi32)

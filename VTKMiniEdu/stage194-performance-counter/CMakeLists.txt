cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage194 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage194_tests
  Tests/test_stage194.cpp
)
target_include_directories(stage194_tests PRIVATE MiniVTK)
target_link_libraries(stage194_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage194_tests COMMAND stage194_tests)

add_executable(stage194_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage194_demo PRIVATE MiniVTK)
target_link_libraries(stage194_demo PRIVATE opengl32 glu32 gdi32)

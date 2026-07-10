cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage21 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage21_tests
  Tests/test_stage21.cpp
)
target_include_directories(stage21_tests PRIVATE MiniVTK)
target_link_libraries(stage21_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage21_tests COMMAND stage21_tests)

add_executable(stage21_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage21_demo PRIVATE MiniVTK)
target_link_libraries(stage21_demo PRIVATE opengl32 glu32 gdi32)

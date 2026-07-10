cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage30 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage30_tests
  Tests/test_stage30.cpp
)
target_include_directories(stage30_tests PRIVATE MiniVTK)
target_link_libraries(stage30_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage30_tests COMMAND stage30_tests)

add_executable(stage30_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage30_demo PRIVATE MiniVTK)
target_link_libraries(stage30_demo PRIVATE opengl32 glu32 gdi32)

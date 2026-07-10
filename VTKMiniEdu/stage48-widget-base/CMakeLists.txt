cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage48 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage48_tests
  Tests/test_stage48.cpp
)
target_include_directories(stage48_tests PRIVATE MiniVTK)
target_link_libraries(stage48_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage48_tests COMMAND stage48_tests)

add_executable(stage48_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage48_demo PRIVATE MiniVTK)
target_link_libraries(stage48_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage103 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage103_tests
  Tests/test_stage103.cpp
)
target_include_directories(stage103_tests PRIVATE MiniVTK)
target_link_libraries(stage103_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage103_tests COMMAND stage103_tests)

add_executable(stage103_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage103_demo PRIVATE MiniVTK)
target_link_libraries(stage103_demo PRIVATE opengl32 glu32 gdi32)

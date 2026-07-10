cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage117 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage117_tests
  Tests/test_stage117.cpp
)
target_include_directories(stage117_tests PRIVATE MiniVTK)
target_link_libraries(stage117_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage117_tests COMMAND stage117_tests)

add_executable(stage117_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage117_demo PRIVATE MiniVTK)
target_link_libraries(stage117_demo PRIVATE opengl32 glu32 gdi32)

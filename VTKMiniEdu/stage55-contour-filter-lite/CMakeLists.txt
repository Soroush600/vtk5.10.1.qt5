cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage55 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage55_tests
  Tests/test_stage55.cpp
)
target_include_directories(stage55_tests PRIVATE MiniVTK)
target_link_libraries(stage55_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage55_tests COMMAND stage55_tests)

add_executable(stage55_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage55_demo PRIVATE MiniVTK)
target_link_libraries(stage55_demo PRIVATE opengl32 glu32 gdi32)

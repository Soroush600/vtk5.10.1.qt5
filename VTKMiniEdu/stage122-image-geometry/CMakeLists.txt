cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage122 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage122_tests
  Tests/test_stage122.cpp
)
target_include_directories(stage122_tests PRIVATE MiniVTK)
target_link_libraries(stage122_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage122_tests COMMAND stage122_tests)

add_executable(stage122_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage122_demo PRIVATE MiniVTK)
target_link_libraries(stage122_demo PRIVATE opengl32 glu32 gdi32)

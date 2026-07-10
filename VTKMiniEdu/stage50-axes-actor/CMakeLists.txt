cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage50 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage50_tests
  Tests/test_stage50.cpp
)
target_include_directories(stage50_tests PRIVATE MiniVTK)
target_link_libraries(stage50_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage50_tests COMMAND stage50_tests)

add_executable(stage50_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage50_demo PRIVATE MiniVTK)
target_link_libraries(stage50_demo PRIVATE opengl32 glu32 gdi32)

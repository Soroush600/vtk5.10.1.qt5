cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage133 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage133_tests
  Tests/test_stage133.cpp
)
target_include_directories(stage133_tests PRIVATE MiniVTK)
target_link_libraries(stage133_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage133_tests COMMAND stage133_tests)

add_executable(stage133_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage133_demo PRIVATE MiniVTK)
target_link_libraries(stage133_demo PRIVATE opengl32 glu32 gdi32)

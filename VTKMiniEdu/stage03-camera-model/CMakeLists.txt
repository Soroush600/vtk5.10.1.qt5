cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage03_tests
  Tests/test_stage03.cpp
)
target_include_directories(stage03_tests PRIVATE MiniVTK)
add_test(NAME stage03_tests COMMAND stage03_tests)

add_executable(stage03_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage03_demo PRIVATE MiniVTK)
target_link_libraries(stage03_demo PRIVATE opengl32 glu32 gdi32)

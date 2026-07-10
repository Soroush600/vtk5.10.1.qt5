cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage197 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage197_tests
  Tests/test_stage197.cpp
)
target_include_directories(stage197_tests PRIVATE MiniVTK)
target_link_libraries(stage197_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage197_tests COMMAND stage197_tests)

add_executable(stage197_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage197_demo PRIVATE MiniVTK)
target_link_libraries(stage197_demo PRIVATE opengl32 glu32 gdi32)

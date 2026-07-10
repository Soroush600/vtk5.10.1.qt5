cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage22 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage22_tests
  Tests/test_stage22.cpp
)
target_include_directories(stage22_tests PRIVATE MiniVTK)
target_link_libraries(stage22_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage22_tests COMMAND stage22_tests)

add_executable(stage22_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage22_demo PRIVATE MiniVTK)
target_link_libraries(stage22_demo PRIVATE opengl32 glu32 gdi32)

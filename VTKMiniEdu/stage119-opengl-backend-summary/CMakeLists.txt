cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage119 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage119_tests
  Tests/test_stage119.cpp
)
target_include_directories(stage119_tests PRIVATE MiniVTK)
target_link_libraries(stage119_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage119_tests COMMAND stage119_tests)

add_executable(stage119_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage119_demo PRIVATE MiniVTK)
target_link_libraries(stage119_demo PRIVATE opengl32 glu32 gdi32)

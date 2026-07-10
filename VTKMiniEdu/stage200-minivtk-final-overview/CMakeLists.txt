cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage200 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage200_tests
  Tests/test_stage200.cpp
)
target_include_directories(stage200_tests PRIVATE MiniVTK)
target_link_libraries(stage200_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage200_tests COMMAND stage200_tests)

add_executable(stage200_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage200_demo PRIVATE MiniVTK)
target_link_libraries(stage200_demo PRIVATE opengl32 glu32 gdi32)

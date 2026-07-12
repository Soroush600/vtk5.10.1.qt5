cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage342 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage342_tests
  Tests/test_stage342.cpp
)
target_include_directories(stage342_tests PRIVATE MiniVTK)
target_link_libraries(stage342_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage342_tests COMMAND stage342_tests)

add_executable(stage342_demo
  Demo/main.cpp
)
target_include_directories(stage342_demo PRIVATE MiniVTK)
target_link_libraries(stage342_demo PRIVATE opengl32 glu32 gdi32)
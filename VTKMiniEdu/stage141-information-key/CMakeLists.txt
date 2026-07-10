cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage141 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage141_tests
  Tests/test_stage141.cpp
)
target_include_directories(stage141_tests PRIVATE MiniVTK)
target_link_libraries(stage141_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage141_tests COMMAND stage141_tests)

add_executable(stage141_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage141_demo PRIVATE MiniVTK)
target_link_libraries(stage141_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage143 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage143_tests
  Tests/test_stage143.cpp
)
target_include_directories(stage143_tests PRIVATE MiniVTK)
target_link_libraries(stage143_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage143_tests COMMAND stage143_tests)

add_executable(stage143_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage143_demo PRIVATE MiniVTK)
target_link_libraries(stage143_demo PRIVATE opengl32 glu32 gdi32)

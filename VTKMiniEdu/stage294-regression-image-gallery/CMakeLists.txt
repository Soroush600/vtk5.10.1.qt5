cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage294 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage294_tests
  Tests/test_stage294.cpp
)
target_include_directories(stage294_tests PRIVATE MiniVTK)
target_link_libraries(stage294_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage294_tests COMMAND stage294_tests)

add_executable(stage294_demo
  Demo/main.cpp
)
target_include_directories(stage294_demo PRIVATE MiniVTK)
target_link_libraries(stage294_demo PRIVATE opengl32 glu32 gdi32)
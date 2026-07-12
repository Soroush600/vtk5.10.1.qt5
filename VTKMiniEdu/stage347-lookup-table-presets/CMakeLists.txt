cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage347 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage347_tests
  Tests/test_stage347.cpp
)
target_include_directories(stage347_tests PRIVATE MiniVTK)
target_link_libraries(stage347_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage347_tests COMMAND stage347_tests)

add_executable(stage347_demo
  Demo/main.cpp
)
target_include_directories(stage347_demo PRIVATE MiniVTK)
target_link_libraries(stage347_demo PRIVATE opengl32 glu32 gdi32)
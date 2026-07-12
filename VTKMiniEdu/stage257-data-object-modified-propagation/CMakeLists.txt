cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage257 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage257_tests
  Tests/test_stage257.cpp
)
target_include_directories(stage257_tests PRIVATE MiniVTK)
target_link_libraries(stage257_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage257_tests COMMAND stage257_tests)

add_executable(stage257_demo
  Demo/main.cpp
)
target_include_directories(stage257_demo PRIVATE MiniVTK)
target_link_libraries(stage257_demo PRIVATE opengl32 glu32 gdi32)
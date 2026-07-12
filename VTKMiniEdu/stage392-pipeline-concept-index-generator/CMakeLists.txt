cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage392 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage392_tests
  Tests/test_stage392.cpp
)
target_include_directories(stage392_tests PRIVATE MiniVTK)
target_link_libraries(stage392_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage392_tests COMMAND stage392_tests)

add_executable(stage392_demo
  Demo/main.cpp
)
target_include_directories(stage392_demo PRIVATE MiniVTK)
target_link_libraries(stage392_demo PRIVATE opengl32 glu32 gdi32)
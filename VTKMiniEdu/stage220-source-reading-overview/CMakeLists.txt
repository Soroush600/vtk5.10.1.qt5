cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage220 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage220_tests
  Tests/test_stage220.cpp
)
target_include_directories(stage220_tests PRIVATE MiniVTK)
target_link_libraries(stage220_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage220_tests COMMAND stage220_tests)

add_executable(stage220_demo
  Demo/main.cpp
)
target_include_directories(stage220_demo PRIVATE MiniVTK)
target_link_libraries(stage220_demo PRIVATE opengl32 glu32 gdi32)


cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage316 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage316_tests
  Tests/test_stage316.cpp
)
target_include_directories(stage316_tests PRIVATE MiniVTK)
target_link_libraries(stage316_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage316_tests COMMAND stage316_tests)

add_executable(stage316_demo
  Demo/main.cpp
)
target_include_directories(stage316_demo PRIVATE MiniVTK)
target_link_libraries(stage316_demo PRIVATE opengl32 glu32 gdi32)
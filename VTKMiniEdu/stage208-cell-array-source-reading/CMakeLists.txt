cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage208 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage208_tests
  Tests/test_stage208.cpp
)
target_include_directories(stage208_tests PRIVATE MiniVTK)
target_link_libraries(stage208_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage208_tests COMMAND stage208_tests)

add_executable(stage208_demo
  Demo/main.cpp
)
target_include_directories(stage208_demo PRIVATE MiniVTK)
target_link_libraries(stage208_demo PRIVATE opengl32 glu32 gdi32)


cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage209 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage209_tests
  Tests/test_stage209.cpp
)
target_include_directories(stage209_tests PRIVATE MiniVTK)
target_link_libraries(stage209_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage209_tests COMMAND stage209_tests)

add_executable(stage209_demo
  Demo/main.cpp
)
target_include_directories(stage209_demo PRIVATE MiniVTK)
target_link_libraries(stage209_demo PRIVATE opengl32 glu32 gdi32)


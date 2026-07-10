cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage19 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage19_tests
  Tests/test_stage19.cpp
)
target_include_directories(stage19_tests PRIVATE MiniVTK)
target_link_libraries(stage19_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage19_tests COMMAND stage19_tests)

add_executable(stage19_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage19_demo PRIVATE MiniVTK)
target_link_libraries(stage19_demo PRIVATE opengl32 glu32 gdi32)

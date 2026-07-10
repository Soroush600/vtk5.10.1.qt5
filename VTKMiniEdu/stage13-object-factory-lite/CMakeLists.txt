cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage13 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage13_tests
  Tests/test_stage13.cpp
)
target_include_directories(stage13_tests PRIVATE MiniVTK)
target_link_libraries(stage13_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage13_tests COMMAND stage13_tests)

add_executable(stage13_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage13_demo PRIVATE MiniVTK)
target_link_libraries(stage13_demo PRIVATE opengl32 glu32 gdi32)

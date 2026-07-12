cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage369 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage369_tests
  Tests/test_stage369.cpp
)
target_include_directories(stage369_tests PRIVATE MiniVTK)
target_link_libraries(stage369_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage369_tests COMMAND stage369_tests)

add_executable(stage369_demo
  Demo/main.cpp
)
target_include_directories(stage369_demo PRIVATE MiniVTK)
target_link_libraries(stage369_demo PRIVATE opengl32 glu32 gdi32)
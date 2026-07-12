cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage367 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage367_tests
  Tests/test_stage367.cpp
)
target_include_directories(stage367_tests PRIVATE MiniVTK)
target_link_libraries(stage367_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage367_tests COMMAND stage367_tests)

add_executable(stage367_demo
  Demo/main.cpp
)
target_include_directories(stage367_demo PRIVATE MiniVTK)
target_link_libraries(stage367_demo PRIVATE opengl32 glu32 gdi32)
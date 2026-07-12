cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage353 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage353_tests
  Tests/test_stage353.cpp
)
target_include_directories(stage353_tests PRIVATE MiniVTK)
target_link_libraries(stage353_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage353_tests COMMAND stage353_tests)

add_executable(stage353_demo
  Demo/main.cpp
)
target_include_directories(stage353_demo PRIVATE MiniVTK)
target_link_libraries(stage353_demo PRIVATE opengl32 glu32 gdi32)
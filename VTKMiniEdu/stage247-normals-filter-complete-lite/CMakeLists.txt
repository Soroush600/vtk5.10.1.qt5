cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage247 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage247_tests
  Tests/test_stage247.cpp
)
target_include_directories(stage247_tests PRIVATE MiniVTK)
target_link_libraries(stage247_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage247_tests COMMAND stage247_tests)

add_executable(stage247_demo
  Demo/main.cpp
)
target_include_directories(stage247_demo PRIVATE MiniVTK)
target_link_libraries(stage247_demo PRIVATE opengl32 glu32 gdi32)
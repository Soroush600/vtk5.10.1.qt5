cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage132 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage132_tests
  Tests/test_stage132.cpp
)
target_include_directories(stage132_tests PRIVATE MiniVTK)
target_link_libraries(stage132_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage132_tests COMMAND stage132_tests)

add_executable(stage132_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage132_demo PRIVATE MiniVTK)
target_link_libraries(stage132_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage390 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage390_tests
  Tests/test_stage390.cpp
)
target_include_directories(stage390_tests PRIVATE MiniVTK)
target_link_libraries(stage390_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage390_tests COMMAND stage390_tests)

add_executable(stage390_demo
  Demo/main.cpp
)
target_include_directories(stage390_demo PRIVATE MiniVTK)
target_link_libraries(stage390_demo PRIVATE opengl32 glu32 gdi32)
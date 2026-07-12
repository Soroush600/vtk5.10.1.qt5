cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage339 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage339_tests
  Tests/test_stage339.cpp
)
target_include_directories(stage339_tests PRIVATE MiniVTK)
target_link_libraries(stage339_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage339_tests COMMAND stage339_tests)

add_executable(stage339_demo
  Demo/main.cpp
)
target_include_directories(stage339_demo PRIVATE MiniVTK)
target_link_libraries(stage339_demo PRIVATE opengl32 glu32 gdi32)
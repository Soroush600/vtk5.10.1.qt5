cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage387 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage387_tests
  Tests/test_stage387.cpp
)
target_include_directories(stage387_tests PRIVATE MiniVTK)
target_link_libraries(stage387_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage387_tests COMMAND stage387_tests)

add_executable(stage387_demo
  Demo/main.cpp
)
target_include_directories(stage387_demo PRIVATE MiniVTK)
target_link_libraries(stage387_demo PRIVATE opengl32 glu32 gdi32)
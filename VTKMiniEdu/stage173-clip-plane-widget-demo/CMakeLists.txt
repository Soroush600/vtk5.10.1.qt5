cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage173 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage173_tests
  Tests/test_stage173.cpp
)
target_include_directories(stage173_tests PRIVATE MiniVTK)
target_link_libraries(stage173_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage173_tests COMMAND stage173_tests)

add_executable(stage173_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage173_demo PRIVATE MiniVTK)
target_link_libraries(stage173_demo PRIVATE opengl32 glu32 gdi32)

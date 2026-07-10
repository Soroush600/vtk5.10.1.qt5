cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage60 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage60_tests
  Tests/test_stage60.cpp
)
target_include_directories(stage60_tests PRIVATE MiniVTK)
target_link_libraries(stage60_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage60_tests COMMAND stage60_tests ${CMAKE_CURRENT_SOURCE_DIR}/Tests/viewer.poly)

add_executable(stage60_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage60_demo PRIVATE MiniVTK)
target_link_libraries(stage60_demo PRIVATE opengl32 glu32 gdi32)

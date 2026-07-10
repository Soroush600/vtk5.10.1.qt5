cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage36 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage36_tests
  Tests/test_stage36.cpp
)
target_include_directories(stage36_tests PRIVATE MiniVTK)
target_link_libraries(stage36_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage36_tests COMMAND stage36_tests ${CMAKE_CURRENT_SOURCE_DIR}/Tests/sample_ascii.stl)

add_executable(stage36_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage36_demo PRIVATE MiniVTK)
target_link_libraries(stage36_demo PRIVATE opengl32 glu32 gdi32)

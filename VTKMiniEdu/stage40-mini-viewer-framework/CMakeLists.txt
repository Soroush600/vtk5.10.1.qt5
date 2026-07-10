cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage40 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage40_tests
  Tests/test_stage40.cpp
)
target_include_directories(stage40_tests PRIVATE MiniVTK)
target_link_libraries(stage40_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage40_tests COMMAND stage40_tests ${CMAKE_CURRENT_SOURCE_DIR}/Tests/viewer.poly)

add_executable(stage40_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage40_demo PRIVATE MiniVTK)
target_link_libraries(stage40_demo PRIVATE opengl32 glu32 gdi32)

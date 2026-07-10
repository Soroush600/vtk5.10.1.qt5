cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage37 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage37_tests
  Tests/test_stage37.cpp
)
target_include_directories(stage37_tests PRIVATE MiniVTK)
target_link_libraries(stage37_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage37_tests COMMAND stage37_tests ${CMAKE_CURRENT_SOURCE_DIR}/Tests/sample.obj)

add_executable(stage37_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage37_demo PRIVATE MiniVTK)
target_link_libraries(stage37_demo PRIVATE opengl32 glu32 gdi32)

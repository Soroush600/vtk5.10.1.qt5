cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage273 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage273_tests
  Tests/test_stage273.cpp
)
target_include_directories(stage273_tests PRIVATE MiniVTK)
target_link_libraries(stage273_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage273_tests COMMAND stage273_tests)

add_executable(stage273_demo
  Demo/main.cpp
)
target_include_directories(stage273_demo PRIVATE MiniVTK)
target_link_libraries(stage273_demo PRIVATE opengl32 glu32 gdi32)
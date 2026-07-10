cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage153 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage153_tests
  Tests/test_stage153.cpp
)
target_include_directories(stage153_tests PRIVATE MiniVTK)
target_link_libraries(stage153_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage153_tests COMMAND stage153_tests)

add_executable(stage153_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage153_demo PRIVATE MiniVTK)
target_link_libraries(stage153_demo PRIVATE opengl32 glu32 gdi32)

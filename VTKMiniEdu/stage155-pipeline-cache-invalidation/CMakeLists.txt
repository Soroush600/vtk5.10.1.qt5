cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage155 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage155_tests
  Tests/test_stage155.cpp
)
target_include_directories(stage155_tests PRIVATE MiniVTK)
target_link_libraries(stage155_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage155_tests COMMAND stage155_tests)

add_executable(stage155_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage155_demo PRIVATE MiniVTK)
target_link_libraries(stage155_demo PRIVATE opengl32 glu32 gdi32)

cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage168 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage168_tests
  Tests/test_stage168.cpp
)
target_include_directories(stage168_tests PRIVATE MiniVTK)
target_link_libraries(stage168_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage168_tests COMMAND stage168_tests)

add_executable(stage168_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage168_demo PRIVATE MiniVTK)
target_link_libraries(stage168_demo PRIVATE opengl32 glu32 gdi32)

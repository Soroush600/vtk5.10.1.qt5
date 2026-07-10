cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage126 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage126_tests
  Tests/test_stage126.cpp
)
target_include_directories(stage126_tests PRIVATE MiniVTK)
target_link_libraries(stage126_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage126_tests COMMAND stage126_tests)

add_executable(stage126_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage126_demo PRIVATE MiniVTK)
target_link_libraries(stage126_demo PRIVATE opengl32 glu32 gdi32)

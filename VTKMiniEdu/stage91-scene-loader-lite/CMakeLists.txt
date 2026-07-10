cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage91 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage91_tests
  Tests/test_stage91.cpp
)
target_include_directories(stage91_tests PRIVATE MiniVTK)
target_link_libraries(stage91_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage91_tests COMMAND stage91_tests)

add_executable(stage91_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage91_demo PRIVATE MiniVTK)
target_link_libraries(stage91_demo PRIVATE opengl32 glu32 gdi32)

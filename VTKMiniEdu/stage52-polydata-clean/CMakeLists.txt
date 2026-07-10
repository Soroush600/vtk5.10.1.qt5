cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage52 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage52_tests
  Tests/test_stage52.cpp
)
target_include_directories(stage52_tests PRIVATE MiniVTK)
target_link_libraries(stage52_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage52_tests COMMAND stage52_tests)

add_executable(stage52_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage52_demo PRIVATE MiniVTK)
target_link_libraries(stage52_demo PRIVATE opengl32 glu32 gdi32)

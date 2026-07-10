cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage79 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage79_tests
  Tests/test_stage79.cpp
)
target_include_directories(stage79_tests PRIVATE MiniVTK)
target_link_libraries(stage79_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage79_tests COMMAND stage79_tests)

add_executable(stage79_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage79_demo PRIVATE MiniVTK)
target_link_libraries(stage79_demo PRIVATE opengl32 glu32 gdi32)

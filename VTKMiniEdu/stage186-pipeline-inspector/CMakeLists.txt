cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage186 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage186_tests
  Tests/test_stage186.cpp
)
target_include_directories(stage186_tests PRIVATE MiniVTK)
target_link_libraries(stage186_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage186_tests COMMAND stage186_tests)

add_executable(stage186_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage186_demo PRIVATE MiniVTK)
target_link_libraries(stage186_demo PRIVATE opengl32 glu32 gdi32)

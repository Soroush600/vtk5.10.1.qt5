cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage189 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage189_tests
  Tests/test_stage189.cpp
)
target_include_directories(stage189_tests PRIVATE MiniVTK)
target_link_libraries(stage189_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage189_tests COMMAND stage189_tests)

add_executable(stage189_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage189_demo PRIVATE MiniVTK)
target_link_libraries(stage189_demo PRIVATE opengl32 glu32 gdi32)

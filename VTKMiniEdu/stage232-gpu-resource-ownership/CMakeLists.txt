cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage232 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage232_tests
  Tests/test_stage232.cpp
)
target_include_directories(stage232_tests PRIVATE MiniVTK)
target_link_libraries(stage232_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage232_tests COMMAND stage232_tests)

add_executable(stage232_demo
  Demo/main.cpp
)
target_include_directories(stage232_demo PRIVATE MiniVTK)
target_link_libraries(stage232_demo PRIVATE opengl32 glu32 gdi32)
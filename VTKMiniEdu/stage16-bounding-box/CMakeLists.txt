cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage16 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage16_tests
  Tests/test_stage16.cpp
)
target_include_directories(stage16_tests PRIVATE MiniVTK)
target_link_libraries(stage16_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage16_tests COMMAND stage16_tests)

add_executable(stage16_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage16_demo PRIVATE MiniVTK)
target_link_libraries(stage16_demo PRIVATE opengl32 glu32 gdi32)

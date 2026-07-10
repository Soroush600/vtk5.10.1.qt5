cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage88 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage88_tests
  Tests/test_stage88.cpp
)
target_include_directories(stage88_tests PRIVATE MiniVTK)
target_link_libraries(stage88_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage88_tests COMMAND stage88_tests)

add_executable(stage88_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage88_demo PRIVATE MiniVTK)
target_link_libraries(stage88_demo PRIVATE opengl32 glu32 gdi32)

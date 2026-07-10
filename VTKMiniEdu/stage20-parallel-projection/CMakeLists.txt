cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage20 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage20_tests
  Tests/test_stage20.cpp
)
target_include_directories(stage20_tests PRIVATE MiniVTK)
target_link_libraries(stage20_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage20_tests COMMAND stage20_tests)

add_executable(stage20_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage20_demo PRIVATE MiniVTK)
target_link_libraries(stage20_demo PRIVATE opengl32 glu32 gdi32)

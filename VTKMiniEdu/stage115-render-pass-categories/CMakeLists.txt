cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage115 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage115_tests
  Tests/test_stage115.cpp
)
target_include_directories(stage115_tests PRIVATE MiniVTK)
target_link_libraries(stage115_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage115_tests COMMAND stage115_tests)

add_executable(stage115_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage115_demo PRIVATE MiniVTK)
target_link_libraries(stage115_demo PRIVATE opengl32 glu32 gdi32)

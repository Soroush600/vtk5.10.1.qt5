cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage375 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage375_tests
  Tests/test_stage375.cpp
)
target_include_directories(stage375_tests PRIVATE MiniVTK)
target_link_libraries(stage375_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage375_tests COMMAND stage375_tests)

add_executable(stage375_demo
  Demo/main.cpp
)
target_include_directories(stage375_demo PRIVATE MiniVTK)
target_link_libraries(stage375_demo PRIVATE opengl32 glu32 gdi32)